/**
 * @file hpwl.cpp
 * @brief HPWL: Cambio de costo al mover o intercambiar celdas.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include "hpwl.hpp"

#include <algorithm>

Hpwl::Hpwl(const Netlist &netlist, const std::vector<int> &x,
           const std::vector<int> &y, int max_degree)
    : netlist_(&netlist), x_(&x), y_(&y), cost_(netlist.num_nets(), 0),
      ignored_net_(netlist.num_nets(), 0), last_query_(netlist.num_nets(), 0),
      current_query_(0), total_(0), ignored_(0) {
  // Costo inicial de cada net (las que superan max_degree quedan en 0)
  for (int n = 0; n < netlist.num_nets(); n++) {
    if (max_degree > 0 && (int)netlist.net_cells(n).size() > max_degree) {
      ignored_net_[n] = 1;
      ignored_++;
      continue;
    }

    cost_[n] = net_cost(n);
    total_ += cost_[n];
  }
}

long long Hpwl::net_cost(int n, int a, int ax, int ay, int b, int bx,
                         int by) const {
  const std::vector<int> &cells = netlist_->net_cells(n);
  if (cells.size() < 2)
    return 0;

  // Caja que encierra a todas las celdas
  int xmin = 0, xmax = 0, ymin = 0, ymax = 0;
  for (size_t i = 0; i < cells.size(); i++) {
    int c = cells[i];

    // Posición real de la celda
    int px = (*x_)[c], py = (*y_)[c];

    // Si la celda es una de las que se quieren mover hipotéticamente,
    // se usa la posición supuesta en vez de la real
    if (c == a) {
      px = ax;
      py = ay;
    } else if (c == b) {
      px = bx;
      py = by;
    }

    if (i == 0) {
      // Primera celda
      xmin = xmax = px;
      ymin = ymax = py;
    } else {
      // Las demás celdas agrandan la caja si quedan fuera de ella
      xmin = std::min(xmin, px);
      xmax = std::max(xmax, px);
      ymin = std::min(ymin, py);
      ymax = std::max(ymax, py);
    }
  }

  // Cálculo del HPWL
  return (long long)(xmax - xmin) + (ymax - ymin);
}

// HPWL de la net n con las coordenadas actuales
long long Hpwl::net_cost(int n) const {
  return net_cost(n, -1, 0, 0, -1, 0, 0);
}

long long Hpwl::delta_move(int c, int x, int y) {
  // Solo cambian las nets de c, se compara contra el costo guardado
  long long delta = 0;
  const std::vector<int> &nets = netlist_->cell_nets(c);
  for (size_t i = 0; i < nets.size(); i++) {
    int n = nets[i];
    if (ignored_net_[n])
      continue;
    delta += net_cost(n, c, x, y, -1, 0, 0) - cost_[n];
  }
  return delta;
}

long long Hpwl::delta_swap(int a, int b) {
  int ax = (*x_)[a], ay = (*y_)[a];
  int bx = (*x_)[b], by = (*y_)[b];

  // Una net con a y b se debe contar solo una vez
  current_query_++;
  long long delta = 0;
  for (int k = 0; k < 2; k++) {
    const std::vector<int> &nets = netlist_->cell_nets(k == 0 ? a : b);
    for (size_t i = 0; i < nets.size(); i++) {
      int n = nets[i];
      if (ignored_net_[n] || last_query_[n] == current_query_)
        continue;
      last_query_[n] = current_query_;
      delta += net_cost(n, a, bx, by, b, ax, ay) - cost_[n];
    }
  }
  return delta;
}

void Hpwl::update(int a, int b) {
  // Cada net afectada se recalcula una sola vez y se corrige el total
  current_query_++;
  for (int k = 0; k < 2; k++) {
    int c = (k == 0) ? a : b;
    if (c < 0)
      continue;
    const std::vector<int> &nets = netlist_->cell_nets(c);
    for (size_t i = 0; i < nets.size(); i++) {
      int n = nets[i];
      if (ignored_net_[n] || last_query_[n] == current_query_)
        continue;
      last_query_[n] = current_query_;
      long long cost = net_cost(n);
      total_ += cost - cost_[n];
      cost_[n] = cost;
    }
  }
}
