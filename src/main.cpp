/**
 * @file main.cpp
 * @brief Programa principal: lee un benchmark, valida el placement inicial,
 * ejecuta el algoritmo de placement para minimizar el HPWL y escribe el .pl de
 * salida.
 *
 * @details Compilación: cmake -S . -B build && cmake --build build
 *
 * Uso: ./build/fpga_place <sitemap> <nets> <pl_inicial> <pl_salida>
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include <stdio.h>

#include <exception>

#include "io.hpp"
#include "metrics.hpp"
#include "placement.hpp"
#include "sa_algorithm.hpp"

int main(int argc, char **argv) {
  if (argc != 5) {
    fprintf(stderr, "Uso: %s <sitemap> <nets> <pl_inicial> <pl_salida>\n",
            argv[0]);
    return 2;
  }

  try {
    // Lectura
    Grid grid = read_sitemap(argv[1]);
    Netlist netlist = read_pl(argv[3]);
    read_nets(argv[2], netlist);
    printf("Grid %dx%d, %d celdas, %d nets\n", grid.width(), grid.height(),
           netlist.num_cells(), netlist.num_nets());

    Placement placement(netlist,
                        grid); // Lanza error si el .pl inicial es ilegal
    printf("Placement inicial: HPWL = %lld\n",
           total_hpwl(netlist, placement.all_x(), placement.all_y()));

    // Algoritmo
    SAparams parameters;
    long long hpwl_sa = simulated_annealing(placement, netlist, grid, parameters);
    long long hpwl_calc = total_hpwl(netlist, placement.all_x(), placement.all_y());
    printf("Placement final: HPWL = %lld\n", hpwl_calc);
    if (hpwl_sa != hpwl_calc)
    fprintf(stderr, "aviso: el HPWL del SA (%lld) no coincide con el recalculado (%lld)\n",
            hpwl_sa, hpwl_calc);

    // Escritura
    write_pl(argv[4], netlist, placement.all_x(), placement.all_y());
    printf("Escrito %s\n", argv[4]);
  } catch (const std::exception &e) {
    fprintf(stderr, "error: %s\n", e.what());
    return 1;
  }
  return 0;
}
