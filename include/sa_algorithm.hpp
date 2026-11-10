/**
 * @file sa_algorithm.hpp
 * @brief Algoritmo de placement por simulated annealing.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#ifndef SA_ALGORITHM_HPP
#define SA_ALGORITHM_HPP

#include "grid.hpp"
#include "netlist.hpp"
#include "placement.hpp"

/**
 * @brief Parámetros del simulated annealing.
 *
 * Se pueden ajustar para cambiar la calidad del resultado (HPWL) y la duración
 * de la corrida. Los valores por defecto son tentativos y se deben calibrar
 * con los benchmarks.
 */
struct SAparams {
  double initial_temp = 100.0; ///< Temperatura inicial: qué tanto se aceptan
                               ///< movimientos malos al inicio, para explorar
                               ///< y no quedar atrapado en un mínimo local.
  double min_temp = 0.01;      ///< Temperatura mínima: al llegar a ella, el
                               ///< algoritmo termina.
  double cooling_rate = 0.95;  ///< Factor por el que se multiplica T después
                               ///< de cada escalón (0 < α < 1).
  long long moves_per_temp = 10000; ///< Movimientos que se intentan en cada
                                    ///< temperatura antes de enfriar.
  int initial_range = 100;     ///< Radio inicial de la ventana de movimiento,
                               ///< en sitios.
  int min_range = 1;           ///< Radio mínimo de la ventana de movimiento,
                               ///< en sitios.
  unsigned seed = 1;           ///< Semilla del generador aleatorio, para que
                               ///< la corrida sea reproducible.
  double time_limit_s = 300.0; ///< Tiempo máximo de la corrida, en segundos.
  int max_attempts = 10;       ///< Intentos para encontrar un destino válido 
                               ///< en la ventana.
};

/**
 * @brief Optimiza el placement con simulated annealing para reducir el HPWL.
 *
 * Parte del placement recibido y propone movimientos (move a un sitio libre o
 * swap con otra celda) dentro de una ventana alrededor de cada celda. Acepta
 * siempre los que bajan el HPWL y los que lo suben con probabilidad
 * e^(-delta/T), mientras la temperatura T baja desde initial_temp hasta
 * min_temp. El placement se mantiene legal en todo momento.
 *
 * @param placement Placement inicial legal; al terminar contiene el resultado.
 * @param netlist Netlist.
 * @param grid Grid de la FPGA.
 * @param parameters Parámetros del algoritmo.
 * @return El HPWL total del placement final.
 */
long long simulated_annealing(Placement &placement, const Netlist &netlist,
                              const Grid &grid, const SAparams &parameters);

#endif
