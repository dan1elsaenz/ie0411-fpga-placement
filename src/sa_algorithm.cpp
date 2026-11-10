/**
 * @file sa_algorithm.cpp
 * @brief Algoritmo de placement por simulated annealing.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include "sa_algorithm.hpp"

#include <vector>
#include <random>
#include <cmath>

#include "metrics.hpp"
#include "netlist.hpp"
#include "placement.hpp"
#include "types.hpp"


enum Movekind {
  NO_MOVE,              // no se encontró un destino válido, entonces no se movió
  MOVE,                 // la celda se movió a un sitio libre
  SWAP,                 // la celda se intercambió con otra
};

struct Move {
  Movekind kind;        // que tipo de movimiento fue
  long long delta;      // cambio de HPWL
  int a;                // celda que se movió (o la primera del swap)
  int b;                // la otra celda en la que ocurrió el SWAP (cuando kind == SWAP)
  int old_x, old_y;     // posición anterior de a (cuando kind == MOVE)
};

// Mueve la celda c a (x, y) y devuelve el cambio de HPWL (nuevo - anterior);
// negativo si el movimiento mejora. Solo recalcula las nets de c.
// La celda debe cumplir can_move(c, x, y). El movimiento queda aplicado: si se
// rechaza, quien llama debe deshacerlo.
static long long apply_move(Placement &placement, const Netlist &netlist,
                            int c, int x, int y) {
  // 1. HPWL de las nets de c antes de mover
  long long before_hpwl = sum_nets_hpwl(netlist, netlist.cell_nets(c), 
                                        placement.all_x(), placement.all_y());
  // 2. Mover la celda
  placement.move(c, x, y);
  // 3. HPWL de las nets de c después de mover
  long long after_hpwl = sum_nets_hpwl(netlist, netlist.cell_nets(c),
                                       placement.all_x(), placement.all_y());
  // 4. Devolver nuevo - anterior
  return after_hpwl - before_hpwl;
}

// Intercambia las celdas c1 y c2 y devuelve el cambio de HPWL (nuevo - anterior);
// negativo si el movimiento mejora. Solo recalcula las nets de c1 y c2, sin
// contar dos veces las que comparten. Las celdas deben cumplir can_swap(c1, c2).
// El swap queda aplicado: para deshacerlo, se llama swap(c1, c2) otra vez.
// nets es un vector de trabajo que se reusa entre llamadas para no reservar
// memoria cada vez; su contenido se sobrescribe.
static long long apply_swap(Placement &placement, const Netlist &netlist,
                            int c1, int c2, std::vector<int> &nets) {
  nets.clear();
  const std::vector<int> &nets_c1 = netlist.cell_nets(c1);
  const std::vector<int> &nets_c2 = netlist.cell_nets(c2);
  size_t i = 0, j = 0;

  while (i < nets_c1.size() && j < nets_c2.size()) {

    if (nets_c1[i] < nets_c2[j]) {
      nets.push_back(nets_c1[i]); i++;
    } else if (nets_c1[i] > nets_c2[j]) {
      nets.push_back(nets_c2[j]); j++;
    } else {
      // para el caso en que sean la misma net
      nets.push_back(nets_c1[i]); i++; j++; 
    }
  }
  // cuando una lista termina se necesita rellenar con el resto que queda de la otra
  while (i < nets_c1.size()) {nets.push_back(nets_c1[i]); i++;}
  while (j < nets_c2.size()) {nets.push_back(nets_c2[j]); j++;}

  // Ahora nets tiene todas las nets afectadas, por lo que se puede calcular HPWL
  // 1. HPWL de las nets de c1 y c2 antes de hacer swap
  long long before_hpwl = sum_nets_hpwl(netlist, nets, placement.all_x(),
                                        placement.all_y());
  // 2. Hacer swap
  placement.swap(c1, c2);
  // 3. HPWL de las nets de c1 y c2 después del swap
  long long after_hpwl = sum_nets_hpwl(netlist, nets, placement.all_x(),
                                       placement.all_y());
  // 4. Devolver nuevo - anterior
  return after_hpwl - before_hpwl;
}

static void undo_move(Placement &placement, const Move &m) { 
  // Si hubo un move
  if (m.kind == MOVE) {
    placement.move(m.a, m.old_x, m.old_y);
  } else if (m.kind == SWAP) {
    placement.swap(m.a, m.b);
  } else {
    // No se realizó el movimiento
  }
}

static Move propose_move(Placement &placement, const Netlist &netlist, 
                         const Grid &grid, const std::vector<int> &movable, 
                         int range, std::mt19937 &rng, 
                         std::vector<int> &nets, int max_attempts) {
  
  // se elige una celda al azar
  std::uniform_int_distribution<int> pick(0, (int)movable.size() - 1);
  int c = movable[pick(rng)];
  
  // se conoce las coordenadas actuales de c
  int cx = placement.x(c);
  int cy = placement.y(c);

  // se definen los rangos para el número aleatorio
  int x_min = std::max(0, cx - range);
  int x_max = std::min(grid.width() - 1, cx + range);
  int y_min = std::max(0, cy - range);
  int y_max = std::min(grid.height() - 1, cy + range);

  // se obtiene las direcciones futuras de la celda
  std::uniform_int_distribution<int> dist_x(x_min, x_max);
  std::uniform_int_distribution<int> dist_y(y_min, y_max);
  
  // se realiza la cantidad de intentos que se tiene en el parámetro
  for (int attempt = 0; attempt < max_attempts; attempt++) {
    int target_x = dist_x(rng);
    int target_y = dist_y(rng);

    // verificar que no sea la posición actual
    if (target_x == cx && target_y == cy)
      continue;
    
    // verificar que sean del mismo tipo las celdas
    if (grid.type_at(target_x, target_y) != netlist.cell(c).type)
      continue;

    int other = placement.occupant(target_x, target_y);
    
    if (other == -1) {
      Move m;
      m.kind = MOVE;
      m.a = c;
      m.old_x = cx;
      m.old_y = cy;
      m.delta = apply_move(placement, netlist, m.a, target_x, target_y);
      return m;
    }

    // se revisa que no sea una posicion fija
    if (netlist.cell(other).fixed)
      continue;

    //ocurre un swap
    Move m;
    m.kind = SWAP;
    m.a = c;
    m.b = other;
    m.delta = apply_swap(placement, netlist, m.a, m.b, nets);
    return m;
  }

  //No sirvió ninguno
  Move m;
  m.kind = NO_MOVE;
  m.delta = 0;
  return m;
}

long long simulated_annealing(Placement &placement, const Netlist &netlist,
                              const Grid &grid, const SAparams &parameters) {
  
  std::mt19937 rng(parameters.seed);
  std::uniform_real_distribution<double> coin(0.0, 1.0);
  std::vector<int> movable_cells, nets;

  // movable_cells sera una lista con los ids de las celdas que se pueden mover
  for (int i = 0; i < netlist.num_cells(); i++) {
    if (!netlist.cell(i).fixed) {
      movable_cells.push_back(i);
    }
  }

  if (movable_cells.empty())
    return total_hpwl(netlist, placement.all_x(), placement.all_y());

  //Se asigna el valor inicial de la temperatura, el rango y además se calcula el hpwl inicial
  double T = parameters.initial_temp;
  int range = parameters.initial_range;
  long long current_hpwl = total_hpwl(netlist, placement.all_x(), placement.all_y());
  
  while (T > parameters.min_temp) {
    for (long long b = 0; b < parameters.moves_per_temp; b++) {
      Move m = propose_move(placement, netlist, grid, movable_cells, range, rng, 
                            nets, parameters.max_attempts);

      if (m.kind == NO_MOVE) continue;

      // m.delta debe de ser negativo para considerar que se disminute el HPWL, debido a su 
      // definicion de nuevo - antiguo, si es mayor se acepta con una probabilidad 
      // de si r es menor a ese exponente. 
      if (m.delta > 0) {
        double r = coin(rng); // r es un decimal al azar entre 0 y 1
        if (r >= std::exp(-m.delta/T)) {
          // si el numero aleatorio es mayor a ese exponente se rechaza el cambio
          undo_move(placement, m);
          continue;
        }
      }
      current_hpwl += m.delta;
    }
    T = T*parameters.cooling_rate;
  }
  return current_hpwl;
}
