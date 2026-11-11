/**
 * @file main.cpp
 * @brief Programa principal: lee un benchmark, valida el placement inicial,
 * ejecuta el algoritmo de placement para minimizar el HPWL y escribe el .pl de
 * salida.
 *
 * @details Compilación: cmake -S . -B build && cmake --build build
 *
 * Uso: ./build/fpga_place <sitemap> <nets> <pl_inicial> <pl_salida>
 *                         [semilla] [inner_num] [segundos] [max_degree]
 *
 * inner_num = 0 y segundos < 0 (valores por defecto) calculan el esfuerzo y el
 * tiempo máximo a partir del tamaño del problema.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include <stdio.h>
#include <stdlib.h>

#include <exception>
#include <vector>

#include "annealer.hpp"
#include "io.hpp"
#include "metrics.hpp"
#include "placement.hpp"

int main(int argc, char **argv) {
  if (argc < 5 || argc > 9) {
    fprintf(stderr,
            "Uso: %s <sitemap> <nets> <pl_inicial> <pl_salida> [semilla] "
            "[inner_num] [segundos] [max_degree]\n",
            argv[0]);
    return 2;
  }

  AnnealOptions options;
  options.verbose = true;
  if (argc > 5)
    options.seed = (unsigned)atoi(argv[5]);
  if (argc > 6)
    options.inner_num = atof(argv[6]);
  if (argc > 7)
    options.max_seconds = atof(argv[7]);
  if (argc > 8)
    options.max_degree = atoi(argv[8]);

  try {
    // Lectura
    Grid grid = read_sitemap(argv[1]);
    Netlist netlist = read_pl(argv[3]);
    read_nets(argv[2], netlist);
    printf("Grid %dx%d, %d celdas, %d nets\n", grid.width(), grid.height(),
           netlist.num_cells(), netlist.num_nets());

    Placement placement(netlist,
                        grid); // Lanza error si el .pl inicial es ilegal
    long long initial_hpwl =
        total_hpwl(netlist, placement.all_x(), placement.all_y());
    printf("Placement inicial: HPWL = %lld\n", initial_hpwl);

    // Algoritmo
    std::vector<int> x0 = placement.all_x();
    std::vector<int> y0 = placement.all_y();
    anneal(netlist, grid, placement, options);

    long long final_hpwl =
        total_hpwl(netlist, placement.all_x(), placement.all_y());
    printf("Placement final: HPWL = %lld\n", final_hpwl);

    // Escritura: si el annealing no mejoró, se escribe el placement inicial
    if (final_hpwl <= initial_hpwl) {
      write_pl(argv[4], netlist, placement.all_x(), placement.all_y());
    } else {
      printf("Sin mejora: se escribe el placement inicial\n");
      write_pl(argv[4], netlist, x0, y0);
    }
    printf("Escrito %s\n", argv[4]);
  } catch (const std::exception &e) {
    fprintf(stderr, "error: %s\n", e.what());
    return 1;
  }
  return 0;
}
