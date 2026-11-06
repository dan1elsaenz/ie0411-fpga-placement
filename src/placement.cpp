/**
 * @file placement.cpp
 * @brief Estado de un placement legal y movimientos permitidos.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include "placement.hpp"

#include <algorithm>
#include <stdexcept>

#include "legality.hpp"

Placement::Placement(const Netlist &netlist, const Grid &grid)
    : netlist_(&netlist), grid_(&grid), x_(netlist.num_cells()),
      y_(netlist.num_cells()), occupant_(grid.width() * grid.height(), -1) {
  // Valores de x/y para cada celda
  for (int c = 0; c < netlist.num_cells(); c++) {
    x_[c] = netlist.cell(c).x;
    y_[c] = netlist.cell(c).y;
  }
  std::vector<std::string> errors = check_legality(netlist, grid, x_, y_, 1);
  if (!errors.empty())
    throw std::runtime_error("el placement inicial no es legal: " + errors[0]);

  for (int c = 0; c < netlist.num_cells(); c++)
    occupant_[grid.site_index(x_[c], y_[c])] = c;
}

int Placement::occupant(int x, int y) const {
  if (!grid_->in_bounds(x, y))
    return -1;
  return occupant_[grid_->site_index(x, y)];
}

bool Placement::can_move(int c, int x, int y) const {
  const Cell &cell = netlist_->cell(c);
  return !cell.fixed && grid_->in_bounds(x, y) &&
         grid_->type_at(x, y) == cell.type && occupant(x, y) < 0;
}

void Placement::move(int c, int x, int y) {
  occupant_[grid_->site_index(x_[c], y_[c])] = -1;
  x_[c] = x;
  y_[c] = y;
  occupant_[grid_->site_index(x, y)] = c;
}

bool Placement::can_swap(int a, int b) const {
  const Cell &ca = netlist_->cell(a);
  const Cell &cb = netlist_->cell(b);
  return a != b && !ca.fixed && !cb.fixed && ca.type == cb.type;
}

void Placement::swap(int a, int b) {
  std::swap(x_[a], x_[b]);
  std::swap(y_[a], y_[b]);
  occupant_[grid_->site_index(x_[a], y_[a])] = a;
  occupant_[grid_->site_index(x_[b], y_[b])] = b;
}
