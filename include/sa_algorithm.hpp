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

#endif
