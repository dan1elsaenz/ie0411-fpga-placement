/**
 * @file annealer.cpp
 * @brief Simulated annealing para minimizar el HPWL de un placement.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include "annealer.hpp"

#include <math.h>
#include <stdio.h>
#include <time.h>

#include <algorithm>
#include <vector>

#include "hpwl.hpp"

namespace {

/**
 * Runtime máximo estimado (s) según las celdas movibles n. Ajuste de potencia
 * a la tabla del enunciado (FPGA01 360 s, FPGA02 900 s, FPGA03 2 h 30 min);
 * nunca menos de 5 min (FPGA00).
 */
double runtime_limit_estimate(double n) {
  double limit = 360.0 * pow(n / 9479.0, 2.07);
  return limit < 300.0 ? 300.0 : limit;
}

/**
 * Tiempo estimado (s) de una corrida con inner_num = 1. Ajuste de potencia a
 * mediciones propias (FPGA01 a FPGA04, 5 procesos a la vez en un equipo de 8
 * núcleos).
 */
double seconds_per_inner(double n) {
  double t = 16.4 * pow(n / 9479.0, 1.9);
  return t < 1e-3 ? 1e-3 : t;
}

/** @brief Generador pseudoaleatorio xorshift64*; igual en todas las plataformas. */
class Rng {
public:
  explicit Rng(unsigned seed) : s_(seed * 2654435761ULL + 88172645463325252ULL) {}

  /** @brief Entero en [0, n). */
  int below(int n) { return (int)(next() % (unsigned long long)n); }

  /** @brief Real en [0, 1). */
  double uniform() { return (next() >> 11) * (1.0 / 9007199254740992.0); }

private:
  unsigned long long next() {
    s_ ^= s_ >> 12;
    s_ ^= s_ << 25;
    s_ ^= s_ >> 27;
    return s_ * 2685821657736338717ULL;
  }

  unsigned long long s_; ///< Estado del generador.
};

/** @brief Resultado de proponer movimientos a una temperatura. */
struct Stats {
  long long valid;    ///< Propuestas legales evaluadas.
  long long accepted; ///< Propuestas aceptadas.
};

/** @brief Estado del annealing y sus operaciones. */
class Annealer {
public:
  Annealer(const Netlist &netlist, const Grid &grid, Placement &placement,
           const AnnealOptions &options)
      : netlist_(netlist), grid_(grid), pl_(placement), opt_(options),
        hpwl_(netlist, placement.all_x(), placement.all_y(),
              options.max_degree),
        rng_(options.seed), start_(clock()), timed_out_(false) {
    for (int c = 0; c < netlist.num_cells(); c++)
      if (!netlist.cell(c).fixed)
        movable_.push_back(c);

    double n = (double)movable_.size();
    inner_ = options.inner_num > 0.0 ? options.inner_num
                                     : default_inner_num((int)movable_.size());
    time_limit_ = options.max_seconds >= 0.0
                      ? options.max_seconds
                      : 0.8 * runtime_limit_estimate(n);
  }

  void run();

private:
  int propose(double temp, int range);
  Stats run_temperature(double temp, int range, long long moves);
  double estimate_sigma();
  bool out_of_time();

  const Netlist &netlist_;
  const Grid &grid_;
  Placement &pl_;
  AnnealOptions opt_;
  Hpwl hpwl_;
  Rng rng_;
  std::vector<int> movable_; ///< Ids de las celdas no fijas.
  clock_t start_;            ///< Instante de inicio.
  bool timed_out_;           ///< true si se agotó el tiempo máximo.
  double inner_;             ///< inner_num que se usa en esta corrida.
  double time_limit_;        ///< Tiempo máximo de CPU en s; 0 = sin límite.
};

bool Annealer::out_of_time() {
  if (time_limit_ <= 0.0)
    return false;
  if ((double)(clock() - start_) / CLOCKS_PER_SEC > time_limit_)
    timed_out_ = true;
  return timed_out_;
}

/**
 * Propone un movimiento y lo aplica si se acepta.
 * temp < 0 acepta todo; temp == 0 acepta solo si no empeora.
 * Devuelve -1 si la propuesta no es legal, 0 si se rechazó y 1 si se aceptó.
 */
int Annealer::propose(double temp, int range) {
  int c = movable_[rng_.below((int)movable_.size())];
  int nx = pl_.x(c) + rng_.below(2 * range + 1) - range;
  int ny = pl_.y(c) + rng_.below(2 * range + 1) - range;
  if (!grid_.in_bounds(nx, ny))
    return -1;

  int other = pl_.occupant(nx, ny);
  bool swap = (other >= 0);
  if (swap ? !pl_.can_swap(c, other) : !pl_.can_move(c, nx, ny))
    return -1;

  long long delta = swap ? hpwl_.delta_swap(c, other)
                         : hpwl_.delta_move(c, nx, ny);

  bool accept = (temp < 0.0) || (delta <= 0) ||
                (temp > 0.0 && rng_.uniform() < exp(-(double)delta / temp));
  if (!accept)
    return 0;

  if (swap) {
    pl_.swap(c, other);
    hpwl_.update(c, other);
  } else {
    pl_.move(c, nx, ny);
    hpwl_.update(c);
  }
  return 1;
}

Stats Annealer::run_temperature(double temp, int range, long long moves) {
  Stats s = {0, 0};
  for (long long i = 0; i < moves; i++) {
    if ((i & 4095) == 0 && out_of_time())
      break;
    int r = propose(temp, range);
    if (r >= 0)
      s.valid++;
    if (r == 1)
      s.accepted++;
  }
  return s;
}

/** Desviación estándar del costo tras N movimientos aceptados (como VPR). */
double Annealer::estimate_sigma() {
  long long n = (long long)movable_.size();
  int range = std::max(grid_.width(), grid_.height());
  double sum = 0.0, sum2 = 0.0;
  long long count = 0;

  for (long long tries = 0; count < n && tries < 20 * n; tries++) {
    if (propose(-1.0, range) == 1) {
      double cost = (double)hpwl_.total();
      sum += cost;
      sum2 += cost * cost;
      count++;
    }
  }
  if (count == 0)
    return 0.0;

  double mean = sum / count;
  double var = sum2 / count - mean * mean;
  return var > 0.0 ? sqrt(var) : 0.0;
}

void Annealer::run() {
  if (movable_.size() < 2 || netlist_.num_nets() == 0)
    return;

  double n = (double)movable_.size();
  long long moves = (long long)(inner_ * pow(n, 4.0 / 3.0));
  if (moves < 1)
    moves = 1;

  double max_range = (double)std::max(grid_.width(), grid_.height());
  double range = max_range;

  long long ignored_start = hpwl_.ignored_total();
  double temp = 20.0 * estimate_sigma();
  if (opt_.verbose)
    printf("inner_num = %.2f, tiempo máximo = %.0f s, T0 = %.2f, movimientos por "
           "temperatura = %lld, nets ignoradas = %d\n",
           inner_, time_limit_, temp, moves, hpwl_.num_ignored());

  while (temp > 0.0 && !timed_out_) {
    Stats s = run_temperature(temp, (int)(range + 0.5), moves);
    double rate = s.valid > 0 ? (double)s.accepted / s.valid : 0.0;

    if (opt_.verbose)
      printf("T = %10.3f  costo = %lld  aceptación = %.3f  rango = %.1f\n", temp,
             hpwl_.total(), rate, range);

    // Calendario de VPR
    double alpha;
    if (rate > 0.96)
      alpha = 0.5;
    else if (rate > 0.8)
      alpha = 0.9;
    else if (rate > 0.15)
      alpha = 0.95;
    else
      alpha = 0.8;
    temp *= alpha;

    range *= (1.0 - 0.44 + rate);
    range = std::min(std::max(range, 1.0), max_range);

    if (temp < 0.005 * (double)hpwl_.total() / netlist_.num_nets())
      break;
  }

  // Pasada final a temperatura 0: solo movimientos que no empeoran
  run_temperature(0.0, (int)(range + 0.5), moves);
  if (opt_.verbose) {
    printf("Final: costo = %lld\n", hpwl_.total());
    if (hpwl_.num_ignored() > 0) {
      long long ignored_end = hpwl_.ignored_total();
      printf("HPWL de las %d nets ignoradas: inicio = %lld, final = %lld "
             "(%+.2f %%); total real final = %lld\n",
             hpwl_.num_ignored(), ignored_start, ignored_end,
             ignored_start > 0
                 ? 100.0 * (double)(ignored_end - ignored_start) / ignored_start
                 : 0.0,
             hpwl_.total() + ignored_end);
    }
  }
}

} // namespace

double default_inner_num(int movable_cells) {
  double n = (double)movable_cells;
  double v = 0.3 * runtime_limit_estimate(n) / seconds_per_inner(n);
  return std::min(std::max(v, 1.0), 100.0);
}

void anneal(const Netlist &netlist, const Grid &grid, Placement &placement,
            const AnnealOptions &options) {
  Annealer annealer(netlist, grid, placement, options);
  annealer.run();
}
