/**
 * @file io.hpp
 * @brief Lectura de los archivos de entrada y escritura del .pl de salida.
 *
 * Todas las funciones lanzan std::runtime_error si el archivo no se puede abrir
 * o tiene un formato inválido.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#ifndef IO_HPP
#define IO_HPP

#include <string>
#include <vector>

#include "grid.hpp"
#include "netlist.hpp"

/**
 * @brief Lee el .sitemap: dimensiones del grid y tipo de cada sitio.
 * @param path Ruta del .sitemap.
 * @return El grid, con las listas de sitios por tipo ya construidas.
 */
Grid read_sitemap(const std::string &path);

/**
 * @brief Lee el .pl de entrada y crea las celdas, en el orden del archivo.
 * @param path Ruta del .pl.
 * @return Netlist con las celdas y sin nets.
 */
Netlist read_pl(const std::string &path);

/**
 * @brief Lee el .nets y agrega las nets al netlist.
 * @param path Ruta del .nets.
 * @param netlist Netlist al que se agregan las nets.
 */
void read_nets(const std::string &path, Netlist &netlist);

/**
 * @brief Escribe un placement en formato .pl: <nombre> <tipo> <x> <y> <M|F>.
 *
 * Escribe las celdas en el orden del netlist y crea las carpetas que falten en
 * path.
 *
 * @param path Ruta del archivo de salida.
 * @param netlist Netlist (nombre, tipo y estado de cada celda).
 * @param x Coordenada x de cada celda, por id.
 * @param y Coordenada y de cada celda, por id.
 */
void write_pl(const std::string &path, const Netlist &netlist,
              const std::vector<int> &x, const std::vector<int> &y);

#endif
