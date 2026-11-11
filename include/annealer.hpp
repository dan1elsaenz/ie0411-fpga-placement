/**
 * @file annealer.hpp
 * @brief Simulated annealing para minimizar el HPWL de un placement.
 *
 * El calendario de temperatura y el rango de movimientos siguen a VPR
 * (Betz y Rose, FPL 1997); ver docs/referencias.md.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#ifndef ANNEALER_HPP
#define ANNEALER_HPP

#include "grid.hpp"
#include "netlist.hpp"
#include "placement.hpp"

/** @brief Parámetros del annealing. */
struct AnnealOptions {
  unsigned seed;      ///< Semilla del generador aleatorio.
  double inner_num;   ///< Movimientos por temperatura = inner_num * N^(4/3),
                      ///< con N = celdas movibles (VPR usa 10).
  int max_degree;     ///< Se ignoran las nets con más celdas; 0 = ninguna.
  double max_seconds; ///< Tiempo máximo de CPU en segundos; 0 = sin límite.
  bool verbose;       ///< true para imprimir una línea por temperatura.

  /** @brief Valores por defecto: semilla 1, inner_num 10, sin límites. */
  AnnealOptions()
      : seed(1), inner_num(10.0), max_degree(0), max_seconds(0.0),
        verbose(false) {}
};

/**
 * @brief Mejora el placement con simulated annealing.
 *
 * Propone mover una celda movible a un sitio dentro de una ventana, o
 * intercambiarla con la celda que lo ocupa. El placement siempre se mantiene
 * legal; las celdas fijas no se mueven.
 *
 * @param netlist Netlist.
 * @param grid Grid de la FPGA.
 * @param placement Placement a mejorar; se modifica en el sitio.
 * @param options Parámetros del annealing.
 * @note El estado final no es necesariamente el mejor visto; quien llama
 * debe comparar el HPWL con el inicial.
 */
void anneal(const Netlist &netlist, const Grid &grid, Placement &placement,
            const AnnealOptions &options);

#endif
