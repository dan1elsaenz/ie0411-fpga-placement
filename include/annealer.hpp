/**
 * @file annealer.hpp
 * @brief Simulated annealing.
 *
 * El calendario de temperatura y el rango de movimientos siguen a VPR
 * (Betz y Rose, FPL 1997).
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#ifndef ANNEALER_HPP
#define ANNEALER_HPP

#include <random>
#include <time.h>
#include <vector>

#include "grid.hpp"
#include "hpwl.hpp"
#include "netlist.hpp"
#include "placement.hpp"

/** @brief Parámetros del annealing. */
struct AnnealOptions {
  unsigned seed;      ///< Semilla del generador aleatorio.
  double inner_num;   ///< Esfuerzo del annealing.
  int max_degree;     ///< Las nets con más celdas que esto se ignoran.
  double max_seconds; ///< Tiempo máximo de CPU en s.

  /** @brief Valores por defecto: semilla 1 y max_degree 500. */
  AnnealOptions()
      : seed(1), inner_num(0.0), max_degree(500), max_seconds(-1.0) {}
};

/** @brief Resultado de proponer movimientos a una temperatura. */
struct Stats {
  long long valid;    ///< Propuestas legales evaluadas.
  long long accepted; ///< Propuestas aceptadas.
};

/**
 * @brief Estado del annealing y sus operaciones.
 *
 * Guarda el placement que se mejora, el HPWL incremental y el generador
 * aleatorio.
 */
class Annealer {
public:
  /**
   * @brief Prepara el annealing.
   * @param netlist Netlist.
   * @param grid Grid de la FPGA.
   * @param placement Placement a mejorar.
   * @param options Parámetros del annealing.
   */
  Annealer(const Netlist &netlist, const Grid &grid, Placement &placement,
           const AnnealOptions &options);

  /** @brief Ejecuta el annealing sobre el placement. */
  void run();

private:
  /**
   * @brief Propone un movimiento y lo aplica si se acepta.
   * @param temp Temperatura. Negativa acepta todo; 0 acepta solo si no empeora.
   * @param range Radio de la ventana donde se busca el destino.
   * @return -1 si la propuesta no es legal, 0 si se rechazó y 1 si se aceptó.
   */
  int propose(double temp, int range);

  /**
   * @brief Elige un destino cerca de las celdas conectadas a c.
   * @param c Celda a mover.
   * @param range Radio de la ventana de movimientos.
   * @param[out] nx Columna del destino.
   * @param[out] ny Fila del destino.
   * @return false si no se pudo (c sin nets útiles); nx y ny no cambian.
   */
  bool directed_target(int c, int range, int &nx, int &ny);

  /**
   * @brief Hace varias propuestas a una misma temperatura.
   * @param temp Temperatura.
   * @param range Radio de la ventana de movimientos.
   * @param moves Cantidad de propuestas a intentar.
   * @return Cuántas fueron legales y cuántas aceptadas.
   */
  Stats run_temperature(double temp, int range, long long moves);

  /**
   * @brief Desviación estándar del costo con movimientos aceptados al azar.
   * @return Sigma, usada para la temperatura inicial (20 veces sigma).
   * @note Modifica el placement.
   */
  double estimate_sigma();

  /**
   * @brief Indica si se agotó el tiempo máximo.
   * @return true si ya pasó time_limit_ segundos de CPU.
   */
  bool out_of_time();

  const Netlist &netlist_;   ///< Netlist asociado.
  const Grid &grid_;         ///< Grid de la FPGA.
  Placement &pl_;            ///< Placement que se mejora.
  Hpwl hpwl_;                ///< HPWL incremental del placement.
  std::mt19937 rng_;         ///< Generador aleatorio.
  std::vector<int> movable_; ///< Ids de las celdas no fijas.
  clock_t start_;            ///< Instante de inicio.
  bool timed_out_;           ///< true si se agotó el tiempo máximo.
  double inner_;             ///< inner_num que se usa en esta corrida.
  double time_limit_;        ///< Tiempo máximo de CPU en s; 0 = sin límite.
};

/**
 * @brief Mejora el placement con simulated annealing.
 *
 * Propone mover una celda movible a un sitio o intercambiarla con la
 * celda que lo ocupa. El placement siempre se mantiene legal y las celdas
 * fijas no se mueven.
 *
 * @param netlist Netlist.
 * @param grid Grid de la FPGA.
 * @param placement Placement a mejorar.
 * @param options Parámetros del annealing.
 */
void anneal(const Netlist &netlist, const Grid &grid, Placement &placement,
            const AnnealOptions &options);

#endif
