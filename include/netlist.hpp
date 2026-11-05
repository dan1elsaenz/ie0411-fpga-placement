/**
 * @file netlist.hpp
 * @brief Netlist del circuito.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#ifndef NETLIST_HPP
#define NETLIST_HPP

#include <string>
#include <vector>

#include "types.hpp"

/** @brief Una celda del circuito. */
struct Cell {
  std::string name; ///< Nombre de la celda.
  SiteType type;    ///< Tipo de recurso que requiere.
  bool fixed;       ///< true si es fija (F); false si no (M).
  int x;            ///< Coordenada x en el .pl de entrada.
  int y;            ///< Coordenada y en el .pl de entrada.
};

/**
 * @brief Celdas y nets del circuito, identificadas por índices.
 *
 * Una net conecta varias celdas y una celda puede pertenecer a varias nets; se
 * guardan ambos sentidos para poder recalcular solo las nets afectadas al mover
 * una celda.
 */
class Netlist {
public:
  /**
   * @brief Agrega una celda.
   * @param cell Celda a agregar.
   * @throws std::runtime_error Si el nombre no es cell_<id>, con <id> igual al
   * orden de inserción.
   */
  void add_cell(const Cell &cell);

  /**
   * @brief Id de una celda a partir de su nombre cell_<id>.
   * @param name Nombre de la celda.
   * @return Id de la celda, o -1 si no existe.
   */
  int cell_id(const std::string &name) const;

  /**
   * @brief Agrega una net.
   * @param name Nombre de la net.
   * @param cells Ids de las celdas conectadas; las repetidas se ignoran.
   */
  void add_net(const std::string &name, const std::vector<int> &cells);

  /**
   * @brief Cantidad de celdas.
   * @return Cantidad de celdas.
   */
  int num_cells() const { return (int)cells_.size(); }

  /**
   * @brief Cantidad de nets.
   * @return Cantidad de nets.
   */
  int num_nets() const { return (int)net_names_.size(); }

  /**
   * @brief Celda con id c.
   * @param c Id de la celda.
   * @return La celda.
   */
  const Cell &cell(int c) const { return cells_[c]; }

  /**
   * @brief Nombre de la net con id n.
   * @param n Id de la net.
   * @return Nombre de la net.
   */
  const std::string &net_name(int n) const { return net_names_[n]; }

  /**
   * @brief Ids de las celdas de la net n.
   * @param n Id de la net.
   * @return Ids de las celdas de la net.
   */
  const std::vector<int> &net_cells(int n) const { return net_cells_[n]; }

  /**
   * @brief Ids de las nets a las que pertenece la celda c.
   * @param c Id de la celda.
   * @return Ids de las nets de la celda.
   */
  const std::vector<int> &cell_nets(int c) const { return cell_nets_[c]; }

private:
  std::vector<Cell> cells_;                 ///< Celdas, por id.
  std::vector<std::string> net_names_;      ///< Nombre de cada net, por id.
  std::vector<std::vector<int>> net_cells_; ///< Celdas de cada net.
  std::vector<std::vector<int>> cell_nets_; ///< Nets de cada celda.
};

#endif
