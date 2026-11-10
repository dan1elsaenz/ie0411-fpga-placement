/**
 * @file metrics.cpp
 * @brief Métrica del placement: Half-Perimeter Wirelength.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include "metrics.hpp"

#include <algorithm>

long long net_hpwl(const Netlist &netlist, int net, const std::vector<int> &x,
                   const std::vector<int> &y) {
  const std::vector<int> &cells = netlist.net_cells(net);

  if (cells.size() < 2)
    return 0;

  int xmin = x[cells[0]], xmax = xmin;
  int ymin = y[cells[0]], ymax = ymin;

  for (size_t i = 1; i < cells.size(); i++) {
    xmin = std::min(xmin, x[cells[i]]);
    xmax = std::max(xmax, x[cells[i]]);
    ymin = std::min(ymin, y[cells[i]]);
    ymax = std::max(ymax, y[cells[i]]);
  }

  return (long long)(xmax - xmin) + (ymax - ymin);
}

long long sum_nets_hpwl(const Netlist &netlist, const std::vector<int> &nets,
                        const std::vector<int> &x, const std::vector<int> &y) {
  long long total = 0;
  for (size_t i = 0; i < nets.size(); i++)
    total += net_hpwl(netlist, nets[i], x, y);

  return total;
}

long long total_hpwl(const Netlist &netlist, const std::vector<int> &x,
                     const std::vector<int> &y) {
  long long total = 0;
  for (int n = 0; n < netlist.num_nets(); n++)
    total += net_hpwl(netlist, n, x, y);

  return total;
}
