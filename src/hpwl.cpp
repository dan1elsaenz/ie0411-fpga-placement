/**
 * @file hpwl.cpp
 * @brief HPWL incremental: cambio de costo al mover o intercambiar celdas.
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
      ignored_net_(netlist.num_nets(), 0), stamp_(netlist.num_nets(), 0),
      query_(0), total_(0), ignored_(0) {
  for (int n = 0; n < netlist.num_nets(); n++) {
    if (max_degree > 0 && (int)netlist.net_cells(n).size() > max_degree) {
      ignored_net_[n] = 1;
      ignored_++;
      continue;
    }
    cost_[n] = net_cost(n, -1, 0, 0, -1, 0, 0);
    total_ += cost_[n];
  }
}

long long Hpwl::net_cost(int n, int a, int ax, int ay, int b, int bx,
                         int by) const {
  const std::vector<int> &cells = netlist_->net_cells(n);
  if (cells.size() < 2)
    return 0;

  int xmin = 0, xmax = 0, ymin = 0, ymax = 0;
  for (size_t i = 0; i < cells.size(); i++) {
    int c = cells[i];
    int px = (*x_)[c], py = (*y_)[c];
    if (c == a) {
      px = ax;
      py = ay;
    } else if (c == b) {
      px = bx;
      py = by;
    }

    if (i == 0) {
      xmin = xmax = px;
      ymin = ymax = py;
    } else {
      xmin = std::min(xmin, px);
      xmax = std::max(xmax, px);
      ymin = std::min(ymin, py);
      ymax = std::max(ymax, py);
    }
  }
  return (long long)(xmax - xmin) + (ymax - ymin);
}

long long Hpwl::ignored_total() const {
  long long total = 0;
  for (int n = 0; n < netlist_->num_nets(); n++)
    if (ignored_net_[n])
      total += net_cost(n, -1, 0, 0, -1, 0, 0);
  return total;
}

long long Hpwl::delta_move(int c, int x, int y) {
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

  // Una net con a y b se cuenta una sola vez
  query_++;
  long long delta = 0;
  for (int k = 0; k < 2; k++) {
    const std::vector<int> &nets = netlist_->cell_nets(k == 0 ? a : b);
    for (size_t i = 0; i < nets.size(); i++) {
      int n = nets[i];
      if (ignored_net_[n] || stamp_[n] == query_)
        continue;
      stamp_[n] = query_;
      delta += net_cost(n, a, bx, by, b, ax, ay) - cost_[n];
    }
  }
  return delta;
}

void Hpwl::recompute(int a, int b) {
  query_++;
  for (int k = 0; k < 2; k++) {
    int c = (k == 0) ? a : b;
    if (c < 0)
      continue;
    const std::vector<int> &nets = netlist_->cell_nets(c);
    for (size_t i = 0; i < nets.size(); i++) {
      int n = nets[i];
      if (ignored_net_[n] || stamp_[n] == query_)
        continue;
      stamp_[n] = query_;
      long long cost = net_cost(n, -1, 0, 0, -1, 0, 0);
      total_ += cost - cost_[n];
      cost_[n] = cost;
    }
  }
}

void Hpwl::update(int c) { recompute(c, -1); }

void Hpwl::update(int a, int b) { recompute(a, b); }
