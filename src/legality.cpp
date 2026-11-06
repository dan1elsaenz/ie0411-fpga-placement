/**
 * @file legality.cpp
 * @brief Verificación de legalidad de un placement.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include "legality.hpp"

#include <sstream>

// Posición como "(x,y)" para los mensajes de error
static std::string at(int x, int y) {
  std::ostringstream ss;
  ss << "(" << x << "," << y << ")";
  return ss.str();
}

std::vector<std::string> check_legality(const Netlist &netlist,
                                        const Grid &grid,
                                        const std::vector<int> &x,
                                        const std::vector<int> &y,
                                        size_t max_messages) {
  std::vector<std::string> errors;
  std::vector<int> occupant(grid.width() * grid.height(), -1);

  for (int c = 0; c < netlist.num_cells() && errors.size() < max_messages;
       c++) {
    const Cell &cell = netlist.cell(c);

    if (cell.fixed && (x[c] != cell.x || y[c] != cell.y)) {
      errors.push_back("la celda fija " + cell.name + " se movió a " +
                       at(x[c], y[c]));
    }
    if (!grid.in_bounds(x[c], y[c])) {
      errors.push_back("la celda " + cell.name + " está fuera del grid en " +
                       at(x[c], y[c]));
      continue;
    }

    SiteType site = grid.type_at(x[c], y[c]);
    if (site == INVALID) {
      errors.push_back("la celda " + cell.name + " está en un sitio INVALID " +
                       at(x[c], y[c]));
    } else if (site != cell.type) {
      errors.push_back("la celda " + cell.name + " (" +
                       site_type_name(cell.type) + ") está en un sitio " +
                       site_type_name(site) + " " + at(x[c], y[c]));
    }

    // Buscar traslapes: Alguna celda de id menor marcó el sitio en occupant
    // antes
    int &other = occupant[grid.site_index(x[c], y[c])];
    if (other >= 0) {
      errors.push_back("las celdas " + netlist.cell(other).name + " y " +
                       cell.name + " se traslapan en " + at(x[c], y[c]));
    } else {
      // Marcar el sitio si no hubo traslape
      other = c;
    }
  }
  return errors;
}
