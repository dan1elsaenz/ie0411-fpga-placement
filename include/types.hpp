/**
 * @file types.hpp
 * @brief Tipos de recurso de la FPGA.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#ifndef TYPES_HPP
#define TYPES_HPP

#include <string>

/**
 * @brief Tipo de recurso de un sitio de la FPGA.
 *
 * Una celda solo puede colocarse en un sitio de su mismo tipo.
 */
enum SiteType {
  CLB = 0,    ///< Bloque lógico configurable.
  RAM = 1,    ///< Bloque de memoria.
  DSP = 2,    ///< Bloque de procesamiento de señales.
  IO = 3,     ///< Pin de entrada/salida.
  INVALID = 4 ///< Sitio inutilizable: ninguna celda puede colocarse aquí.
};

/** @brief Cantidad de valores de SiteType. */
const int NUM_SITE_TYPES = 5;

/**
 * @brief Convierte el nombre de un tipo ("CLB", "RAM", "DSP", "IO", "INVALID")
 * a SiteType.
 * @param s String del tipo.
 * @return El tipo correspondiente.
 * @throws std::runtime_error Si s no es un tipo conocido.
 */
SiteType parse_site_type(const std::string &s);

/**
 * @brief Nombre de un tipo, inverso de parse_site_type().
 * @param t Tipo de sitio.
 * @return String del tipo.
 */
const char *site_type_name(SiteType t);

#endif
