/**
 * @file annealer.cpp
 * @brief Simulated annealing.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include "annealer.hpp"

#include <algorithm>
#include <math.h>

// Esfuerzo y tiempo máximo según las celdas movibles
static void default_effort(int movable_cells, double &inner_num,
                           double &max_seconds) {
  if (movable_cells < 1000) {
    inner_num = 430.0;
    max_seconds = 270.0;
  } else if (movable_cells < 12000) {
    inner_num = 10.0;
    max_seconds = 324.0;
  } else if (movable_cells < 30000) {
    inner_num = 9.0;
    max_seconds = 810.0;
  } else {
    inner_num = 12.0;
    max_seconds = 10800.0;
  }
}

// Probabilidad de proponer un destino cerca de las celdas conectadas y grado
// máximo de las nets que se consideran para ello
static const double kDirectedProb = 0.6;
static const int kDirectedMaxDegree = 100;

// Entero entre [0, n)
static int rand_below(std::mt19937 &rng, int n) {
  return (int)(rng() % (unsigned)n);
}

// Real entre [0, 1)
static double rand_uniform(std::mt19937 &rng) {
  return rng() * (1.0 / 4294967296.0);
}

Annealer::Annealer(const Netlist &netlist, const Grid &grid,
                   Placement &placement, const AnnealOptions &options)
    : netlist_(netlist), grid_(grid), pl_(placement),
      hpwl_(netlist, placement.all_x(), placement.all_y(), options.max_degree),
      rng_(options.seed), start_(clock()), timed_out_(false) {
  // Registrar celdas movibles
  for (int c = 0; c < netlist.num_cells(); c++)
    if (!netlist.cell(c).fixed)
      movable_.push_back(c);

  // Tomar de la tabla de tamaños
  double auto_inner, auto_seconds;
  default_effort((int)movable_.size(), auto_inner, auto_seconds);
  inner_ = options.inner_num > 0.0 ? options.inner_num : auto_inner;
  time_limit_ = options.max_seconds >= 0.0 ? options.max_seconds : auto_seconds;
}

bool Annealer::out_of_time() {
  if (time_limit_ <= 0.0)
    return false;
  if ((double)(clock() - start_) / CLOCKS_PER_SEC > time_limit_)
    timed_out_ = true;
  return timed_out_;
}

// Destino cerca de las celdas conectadas: un punto al azar dentro de la caja
// que encierra a las demás celdas de una net de c, recortado a la ventana
bool Annealer::directed_target(int c, int range, int &nx, int &ny) {
  const std::vector<int> &nets = netlist_.cell_nets(c);
  if (nets.empty())
    return false;

  const std::vector<int> &cells =
      netlist_.net_cells(nets[rand_below(rng_, (int)nets.size())]);
  if (cells.size() < 2 || (int)cells.size() > kDirectedMaxDegree)
    return false;

  int xmin = pl_.x(cells[0]), xmax = xmin, ymin = pl_.y(cells[0]), ymax = ymin;
  bool any = false;
  for (size_t i = 0; i < cells.size(); i++) {
    int d = cells[i];
    if (d == c)
      continue;
    xmin = any ? std::min(xmin, pl_.x(d)) : pl_.x(d);
    xmax = any ? std::max(xmax, pl_.x(d)) : pl_.x(d);
    ymin = any ? std::min(ymin, pl_.y(d)) : pl_.y(d);
    ymax = any ? std::max(ymax, pl_.y(d)) : pl_.y(d);
    any = true;
  }
  if (!any)
    return false;

  nx = xmin + rand_below(rng_, xmax - xmin + 1);
  ny = ymin + rand_below(rng_, ymax - ymin + 1);
  nx = std::min(std::max(nx, pl_.x(c) - range), pl_.x(c) + range);
  ny = std::min(std::max(ny, pl_.y(c) - range), pl_.y(c) + range);
  return true;
}

int Annealer::propose(double temp, int range) {
  // Celda al azar y destino al azar dentro de la ventana de radio range
  int c = movable_[rand_below(rng_, (int)movable_.size())];
  int nx = pl_.x(c) + rand_below(rng_, 2 * range + 1) - range;
  int ny = pl_.y(c) + rand_below(rng_, 2 * range + 1) - range;

  // Con probabilidad kDirectedProb el destino se acerca a las celdas
  // conectadas (no al estimar sigma, donde temp < 0)
  if (temp >= 0.0 && rand_uniform(rng_) < kDirectedProb)
    directed_target(c, range, nx, ny);

  if (nx == pl_.x(c) && ny == pl_.y(c))
    return -1;
  if (!grid_.in_bounds(nx, ny))
    return -1;

  // Si el destino está ocupado se intercambia, si no se mueve
  int other = pl_.occupant(nx, ny);
  bool swap = (other >= 0);
  if (swap ? !pl_.can_swap(c, other) : !pl_.can_move(c, nx, ny))
    return -1;

  long long delta =
      swap ? hpwl_.delta_swap(c, other) : hpwl_.delta_move(c, nx, ny);

  // Lo que mejora se acepta, lo que empeora con probabilidad exp(-delta / temp)
  bool accept = (temp < 0.0) || (delta <= 0) ||
                (temp > 0.0 && rand_uniform(rng_) < exp(-(double)delta / temp));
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

// El tiempo se revisa cada 4096 propuestas para no llamar a clock() siempre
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

// Como VPR: se miden N movimientos aceptados, con N = celdas movibles, y se
// rinde tras 20 N intentos si casi nada se acepta
double Annealer::estimate_sigma() {
  long long n = (long long)movable_.size();
  int range = std::max(grid_.width(), grid_.height());
  double sum = 0.0, sum2 = 0.0;
  long long count = 0;

  for (long long tries = 0; count < n && tries < 20 * n; tries++) {
    if (propose(-1.0, range) == 1) {
      double cost = (double)hpwl_.annealing_cost();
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

  // Calendario de VPR: empieza con una ventana del tamaño del grid y una
  // temperatura 20 veces la desviación estándar del costo
  double max_range = (double)std::max(grid_.width(), grid_.height());
  double range = max_range;

  double temp = 20.0 * estimate_sigma();

  while (temp > 0.0 && !timed_out_) {
    Stats s = run_temperature(temp, (int)(range + 0.5), moves);
    double rate = s.valid > 0 ? (double)s.accepted / s.valid : 0.0;

    // Enfriamiento más lento cuando la tasa de aceptación es media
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

    // La ventana se ajusta para mantener una aceptación cercana a 0.44
    range *= (1.0 - 0.44 + rate);
    range = std::min(std::max(range, 1.0), max_range);

    // Se detiene cuando la temperatura es pequeña frente al costo por net
    if (temp < 0.005 * (double)hpwl_.annealing_cost() / netlist_.num_nets())
      break;
  }

  // Pasada final a temperatura 0: solo movimientos que no empeoran
  run_temperature(0.0, (int)(range + 0.5), moves);
}

void anneal(const Netlist &netlist, const Grid &grid, Placement &placement,
            const AnnealOptions &options) {
  Annealer annealer(netlist, grid, placement, options);
  annealer.run();
}
