/**
 * @file types.cpp
 * @brief Tipos de recurso de la FPGA.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include "types.hpp"

#include <stdexcept>

SiteType parse_site_type(const std::string &s) {
  if (s == "CLB")
    return CLB;
  if (s == "RAM")
    return RAM;
  if (s == "DSP")
    return DSP;
  if (s == "IO")
    return IO;
  if (s == "INVALID")
    return INVALID;
  throw std::runtime_error("tipo desconocido '" + s + "'");
}

const char *site_type_name(SiteType t) {
  switch (t) {
  case CLB:
    return "CLB";
  case RAM:
    return "RAM";
  case DSP:
    return "DSP";
  case IO:
    return "IO";
  case INVALID:
    return "INVALID";
  }
  return "?";
}
