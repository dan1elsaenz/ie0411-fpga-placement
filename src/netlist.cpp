/**
 * @file netlist.cpp
 * @brief Netlist del circuito.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include "netlist.hpp"

#include <algorithm>
#include <stdexcept>

// Las celdas se llaman cell_<id> y vienen en orden, así que el id es el número
// del nombre
static const std::string CELL_PREFIX = "cell_";

void Netlist::add_cell(const Cell &cell) {
  int id = num_cells();
  if (cell.name != CELL_PREFIX + std::to_string(id)) {
    throw std::runtime_error("se esperaba la celda '" + CELL_PREFIX +
                             std::to_string(id));
  }
  cells_.push_back(cell);
  cell_nets_.push_back(std::vector<int>());
}

int Netlist::cell_id(const std::string &name) const {
  int id = std::stoi(name.substr(name.find('_') + 1));
  return id < num_cells() ? id : -1;
}

void Netlist::add_net(const std::string &name, const std::vector<int> &cells) {
  // Ordenar y quitar repetidas (en caso de haberlas)
  std::vector<int> unique_cells = cells;
  std::sort(unique_cells.begin(), unique_cells.end());
  unique_cells.erase(std::unique(unique_cells.begin(), unique_cells.end()),
                     unique_cells.end());

  int n = num_nets();
  net_names_.push_back(name);
  net_cells_.push_back(unique_cells);
  for (size_t i = 0; i < unique_cells.size(); i++)
    cell_nets_[unique_cells[i]].push_back(n);
}
