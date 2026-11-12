/**
 * @file placement.hpp
 * @brief Estado de un placement legal y movimientos permitidos.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#ifndef PLACEMENT_HPP
#define PLACEMENT_HPP

#include <vector>

#include "grid.hpp"
#include "netlist.hpp"

/**
 * @brief Placement legal: posición de cada celda y qué celda ocupa cada sitio.
 *
 * move() y swap() solo deben llamarse si can_move() o can_swap() lo permiten.
 */
class Placement {
public:
  /**
   * @brief Crea un placement con las posiciones iniciales del netlist (.pl).
   * @param netlist Netlist.
   * @param grid Grid de la FPGA.
   * @throws std::runtime_error Si las posiciones iniciales no son legales.
   */
  Placement(const Netlist &netlist, const Grid &grid);

  /**
   * @brief Coordenada x de la celda c.
   * @param c Id de la celda.
   * @return Coordenada x de la celda.
   */
  int x(int c) const { return x_[c]; }

  /**
   * @brief Coordenada y de la celda c.
   * @param c Id de la celda.
   * @return Coordenada y de la celda.
   */
  int y(int c) const { return y_[c]; }

  /**
   * @brief Coordenadas x de todas las celdas, por id.
   * @return Vector con la coordenada x de cada celda.
   */
  const std::vector<int> &all_x() const { return x_; }

  /**
   * @brief Coordenadas y de todas las celdas, por id.
   * @return Vector con la coordenada y de cada celda.
   */
  const std::vector<int> &all_y() const { return y_; }

  /**
   * @brief Celda que ocupa un sitio.
   * @param x Coordenada x (columna) del sitio.
   * @param y Coordenada y (fila) del sitio.
   * @return Id de la celda, o -1 si el sitio está libre o fuera del grid.
   */
  int occupant(int x, int y) const;

  /**
   * @brief Indica si la celda c puede moverse a (x, y).
   * @param c Id de la celda.
   * @param x Coordenada x del destino.
   * @param y Coordenada y del destino.
   * @return true si c no es fija y el destino está en el grid, es de su
   * mismo tipo y está libre.
   */
  bool can_move(int c, int x, int y) const;

  /**
   * @brief Mueve la celda c a (x, y) libre.
   * @param c Id de la celda.
   * @param x Coordenada x del destino.
   * @param y Coordenada y del destino.
   */
  void move(int c, int x, int y);

  /**
   * @brief Indica si las celdas a y b pueden intercambiar posición.
   * @param a Id de la primera celda.
   * @param b Id de la segunda celda.
   * @return true si son distintas, ninguna es fija y son del mismo tipo.
   */
  bool can_swap(int a, int b) const;

  /**
   * @brief Intercambia las posiciones de las celdas a y b.
   * @param a Id de la primera celda.
   * @param b Id de la segunda celda.
   */
  void swap(int a, int b);

  /**
   * @brief HPWL real del placement: suma del HPWL de todas las nets.
   *
   * Recorre todo el netlist sin ignorar ninguna net, así que sirve para medir
   * el resultado final y para comprobar el costo incremental del annealing.
   *
   * @return El HPWL total.
   */
  long long hpwl() const;

private:
  const Netlist *netlist_;    ///< Netlist asociado.
  const Grid *grid_;          ///< Grid asociado.
  std::vector<int> x_;        ///< Coordenada x de cada celda, por id.
  std::vector<int> y_;        ///< Coordenada y de cada celda, por id.
  std::vector<int> occupant_; ///< Grid aplanado con la celda de cada sitio (-1
                              ///< si libre), por índice de sitio.
};

#endif
