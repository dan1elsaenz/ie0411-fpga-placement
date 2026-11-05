/**
 * @file grid.cpp
 * @brief Arquitectura física de la FPGA.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include "grid.hpp"

Grid::Grid(int width, int height)
    : width_(width), height_(height), types_(width * height, INVALID) {}

void Grid::build_site_lists() {
  for (int t = 0; t < NUM_SITE_TYPES; t++)
    sites_by_type_[t].clear();
  for (int s = 0; s < (int)types_.size(); s++)
    sites_by_type_[types_[s]].push_back(s);
}
