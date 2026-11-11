/**
 * @file hpwl.hpp
 * @brief HPWL incremental: cambio de costo al mover o intercambiar celdas.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#ifndef HPWL_HPP
#define HPWL_HPP

#include <vector>

#include "netlist.hpp"

/**
 * @brief Mantiene el HPWL total y calcula cuánto cambia al mover celdas.
 *
 * Mover una celda solo afecta a sus nets, así que el cambio se calcula
 * recorriendo solo esas nets en vez de todo el diseño.
 * Guarda el HPWL de cada net para no recalcular las viejas.
 *
 * Las coordenadas se leen de los vectores recibidos en el constructor,
 * que deben seguir vivos y actualizarse fuera de esta clase.
 */
class Hpwl {
public:
  /**
   * @brief Calcula el HPWL de cada net con las coordenadas actuales.
   * @param netlist Netlist.
   * @param x Coordenada x de cada celda, por id.
   * @param y Coordenada y de cada celda, por id.
   * @param max_degree Las nets con más celdas que este valor se ignoran.
   */
  Hpwl(const Netlist &netlist, const std::vector<int> &x,
       const std::vector<int> &y, int max_degree = 0);

  /**
   * @brief HPWL total de las nets que no se ignoran.
   * @return Suma del HPWL guardado de cada net.
   */
  long long total() const { return total_; }

  /**
   * @brief Cantidad de nets ignoradas por max_degree.
   * @return Cantidad de nets ignoradas.
   */
  int num_ignored() const { return ignored_; }

  /**
   * @brief HPWL actual de las nets ignoradas por max_degree.
   * @return Suma del HPWL de las nets ignoradas con las coordenadas actuales.
   * @note Recorre todas esas nets (no es incremental); úsese solo para medir.
   */
  long long ignored_total() const;

  /**
   * @brief Cambio del HPWL total si la celda c se mueve a (x, y).
   * @param c Id de la celda.
   * @param x Coordenada x del destino.
   * @param y Coordenada y del destino.
   * @return HPWL nuevo menos HPWL actual (negativo si mejora).
   * @note No modifica las coordenadas ni el total.
   */
  long long delta_move(int c, int x, int y);

  /**
   * @brief Cambio del HPWL total si las celdas a y b intercambian posición.
   * @param a Id de la primera celda.
   * @param b Id de la segunda celda.
   * @return HPWL nuevo menos HPWL actual (negativo si mejora).
   * @note No modifica las coordenadas ni el total.
   */
  long long delta_swap(int a, int b);

  /**
   * @brief Actualiza el HPWL guardado después de mover la celda c.
   * @param c Id de la celda movida.
   * @pre Las coordenadas de c ya cambiaron en los vectores.
   */
  void update(int c);

  /**
   * @brief Actualiza el HPWL guardado después de intercambiar a y b.
   * @param a Id de la primera celda.
   * @param b Id de la segunda celda.
   * @pre Las coordenadas de a y b ya cambiaron en los vectores.
   */
  void update(int a, int b);

private:
  /**
   * @brief HPWL de la net n suponiendo que a y b están en otra posición.
   * @param n Id de la net.
   * @param a Id de la primera celda movida, o -1.
   * @param ax Coordenada x supuesta de a.
   * @param ay Coordenada y supuesta de a.
   * @param b Id de la segunda celda movida, o -1.
   * @param bx Coordenada x supuesta de b.
   * @param by Coordenada y supuesta de b.
   * @return HPWL de la net con esas posiciones.
   */
  long long net_cost(int n, int a, int ax, int ay, int b, int bx, int by) const;

  /**
   * @brief Recalcula el HPWL guardado de las nets de a y b.
   * @param a Id de la primera celda.
   * @param b Id de la segunda celda, o -1.
   */
  void recompute(int a, int b);

  const Netlist *netlist_;        ///< Netlist asociado.
  const std::vector<int> *x_;     ///< Coordenada x de cada celda, por id.
  const std::vector<int> *y_;     ///< Coordenada y de cada celda, por id.
  std::vector<long long> cost_;   ///< HPWL guardado de cada net, por id.
  std::vector<char> ignored_net_; ///< 1 si la net se ignora, por id.
  std::vector<unsigned> stamp_;   ///< Última consulta que visitó cada net.
  unsigned query_;                ///< Número de consulta actual.
  long long total_;               ///< HPWL total de las nets no ignoradas.
  int ignored_;                   ///< Cantidad de nets ignoradas.
};

#endif
