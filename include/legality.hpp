/**
 * @file legality.hpp
 * @brief Verificación de legalidad de un placement.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#ifndef LEGALITY_HPP
#define LEGALITY_HPP

#include <string>
#include <vector>

#include "netlist.hpp"
#include "grid.hpp"

/**
 * @brief Revisa que un placement sea legal según el enunciado.
 *
 * Condiciones: cada celda dentro del grid, en un sitio que no es INVALID,
 * de su mismo tipo, sin dos celdas en el mismo sitio y con las celdas fijas en su
 * posición original.
 *
 * @param netlist Netlist.
 * @param grid Grid de la FPGA.
 * @param x Coordenada x de cada celda, por id.
 * @param y Coordenada y de cada celda, por id.
 * @param max_messages Cantidad máxima de violaciones a reportar.
 * @return Un mensaje por violación (hasta max_messages); vacío si el placement es legal.
 */
std::vector<std::string> check_legality(const Netlist& netlist, const Grid& grid,
                                        const std::vector<int>& x, const std::vector<int>& y,
                                        size_t max_messages = 20);

#endif
