/**
 * @file metrics.hpp
 * @brief Métrica del placement: Half-Perimeter Wirelength.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#ifndef METRICS_HPP
#define METRICS_HPP

#include <vector>

#include "netlist.hpp"

/**
 * @brief HPWL de una net: (x máx - x mín) + (y máx - y mín) sobre sus celdas.
 * @param netlist Netlist.
 * @param net Id de la net.
 * @param x Coordenada x de cada celda, por id.
 * @param y Coordenada y de cada celda, por id.
 * @return El HPWL de la net; 0 si tiene menos de 2 celdas.
 */
long long net_hpwl(const Netlist &netlist, int net, const std::vector<int> &x,
                   const std::vector<int> &y);

/**
 * @brief HPWL total: suma del HPWL de todas las nets.
 * @param netlist Netlist.
 * @param x Coordenada x de cada celda, por id.
 * @param y Coordenada y de cada celda, por id.
 * @return El HPWL total.
 */
long long total_hpwl(const Netlist &netlist, const std::vector<int> &x,
                     const std::vector<int> &y);

#endif
