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
                      ///< con N = celdas movibles (VPR usa 10). 0 = automático:
                      ///< default_inner_num(N).
  int max_degree;     ///< Las nets con más celdas que esto se ignoran durante
                      ///< el annealing (cuestan 0); 0 = ninguna. Las nets
                      ///< gigantes dominan el tiempo de cada movimiento.
  double max_seconds; ///< Tiempo máximo de CPU en segundos. 0 = sin límite;
                      ///< negativo = automático (80 % del límite estimado).
  bool verbose;       ///< true para imprimir una línea por temperatura.

  /** @brief Valores por defecto: semilla 1, inner_num y tiempo automáticos,
   * max_degree 500. */
  AnnealOptions()
      : seed(1), inner_num(0.0), max_degree(500), max_seconds(-1.0),
        verbose(false) {}
};

/**
 * @brief inner_num recomendado según el tamaño del problema.
 *
 * Apunta a usar cerca del 30 % del runtime máximo del enunciado, estimando
 * ese máximo y el tiempo de una corrida a partir del número de celdas. Es una
 * fórmula fija (no mide el equipo), así que con la misma semilla da siempre el
 * mismo resultado. Ver los ajustes en annealer.cpp.
 *
 * @param movable_cells Cantidad de celdas movibles.
 * @return Un valor entre 1 y 100.
 */
double default_inner_num(int movable_cells);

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
