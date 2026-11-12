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
