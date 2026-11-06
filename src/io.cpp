/**
 * @file io.cpp
 * @brief Lectura de los archivos de entrada y escritura del .pl de salida.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#include "io.hpp"

#include <stdlib.h>
#include <sys/stat.h>

#include <fstream>
#include <sstream>
#include <stdexcept>

// Lanza std::runtime_error con el mensaje "archivo:línea: motivo"
static void fail(const std::string &path, int line, const std::string &msg) {
  std::ostringstream ss;
  ss << path << ":" << line << ": " << msg;
  throw std::runtime_error(ss.str());
}

// Abre el archivo para lectura; lanza std::runtime_error si no se puede abrir
static void open_file(std::ifstream &in, const std::string &path) {
  in.open(path.c_str());
  if (!in)
    throw std::runtime_error("no se pudo abrir '" + path + "'");
}

// Lee la siguiente línea no vacía y la separa en palabras
// Devuelve false al final del archivo
static bool next_line(std::ifstream &in, int &lineno,
                      std::vector<std::string> &words) {
  std::string line;
  while (std::getline(in, line)) {
    lineno++;
    words.clear();
    std::istringstream ss(line);
    std::string w;
    while (ss >> w)
      words.push_back(w);
    if (!words.empty())
      return true;
  }
  return false;
}

// Convierte un string a entero; si no es un número, falla con archivo y línea
static int to_int(const std::string &path, int line, const std::string &s) {
  char *end = NULL;
  long v = strtol(s.c_str(), &end, 10);
  if (s.empty() || *end != '\0')
    fail(path, line, "se esperaba un entero, se leyó '" + s + "'");
  return (int)v;
}

// Convierte un string ("CLB", "RAM", etc) a SiteType; si no es un tipo
// conocido, falla con archivo y línea
static SiteType to_type(const std::string &path, int line,
                        const std::string &s) {
  try {
    return parse_site_type(s);
  } catch (const std::exception &e) {
    fail(path, line, e.what());
  }
  return INVALID;
}

Grid read_sitemap(const std::string &path) {
  std::ifstream in;
  open_file(in, path);
  int lineno = 0;
  std::vector<std::string> w;

  // Primera línea: dimensiones del grid, "<ancho> <alto>"
  if (!next_line(in, lineno, w))
    throw std::runtime_error(path + ": archivo vacío");
  if (w.size() != 2)
    fail(path, lineno, "se esperaba '<ancho> <alto>'");
  int width = to_int(path, lineno, w[0]);
  int height = to_int(path, lineno, w[1]);
  if (width <= 0 || height <= 0)
    fail(path, lineno, "dimensiones inválidas");

  // Todos los sitios empiezan como INVALID
  // "seen" detecta sitios repetidos
  Grid grid(width, height);
  std::vector<bool> seen(width * height, false);
  // Resto de líneas: un sitio por línea, "<x> <y> <tipo>"
  while (next_line(in, lineno, w)) {
    if (w.size() != 3)
      fail(path, lineno, "se esperaba '<x> <y> <tipo>'");
    int x = to_int(path, lineno, w[0]);
    int y = to_int(path, lineno, w[1]);
    if (!grid.in_bounds(x, y))
      fail(path, lineno, "sitio fuera del grid");
    if (seen[grid.site_index(x, y)])
      fail(path, lineno, "sitio repetido");
    seen[grid.site_index(x, y)] = true;
    grid.set_type(x, y, to_type(path, lineno, w[2]));
  }

  // Con todos los tipos asignados, arma las listas de sitios por tipo
  grid.build_site_lists();

  return grid;
}

Netlist read_pl(const std::string &path) {
  std::ifstream in;
  open_file(in, path);
  int lineno = 0;
  std::vector<std::string> w;
  Netlist netlist;

  // Una celda por línea: "<nombre> <tipo> <x> <y> <M|F>"
  // El id de cada celda es su orden en el archivo
  while (next_line(in, lineno, w)) {
    if (w.size() != 5)
      fail(path, lineno, "se esperaba '<nombre> <tipo> <x> <y> <M|F>'");
    // Armar la celda con los campos de la línea
    Cell cell;
    cell.name = w[0];
    cell.type = to_type(path, lineno, w[1]);
    cell.x = to_int(path, lineno, w[2]);
    cell.y = to_int(path, lineno, w[3]);
    if (w[4] != "M" && w[4] != "F")
      fail(path, lineno, "el estado debe ser M o F");
    cell.fixed = (w[4] == "F");
    // Agregar la celda: add_cell valida que el nombre sea cell_<id> en orden
    try {
      netlist.add_cell(cell);
    } catch (const std::exception &e) {
      fail(path, lineno, e.what());
    }
  }
  return netlist;
}

void read_nets(const std::string &path, Netlist &netlist) {
  std::ifstream in;
  open_file(in, path);
  int lineno = 0;
  std::vector<std::string> w;

  // Una net por línea: "<nombre_net> <celda> <celda> ..."
  while (next_line(in, lineno, w)) {
    // Convertir los nombres de celda a ids
    // w[0] es el nombre de la net
    std::vector<int> cells;
    for (size_t i = 1; i < w.size(); i++) {
      int id = netlist.cell_id(w[i]);
      if (id < 0)
        fail(path, lineno,
             "la net '" + w[0] + "' usa una celda desconocida '" + w[i] + "'");
      cells.push_back(id);
    }
    // Agregar la net
    netlist.add_net(w[0], cells);
  }
}

void write_pl(const std::string &path, const Netlist &netlist,
              const std::vector<int> &x, const std::vector<int> &y) {
  // Crear cada carpeta del camino
  for (size_t i = 1; i < path.size(); i++) {
    if (path[i] == '/')
      mkdir(path.substr(0, i).c_str(), 0755);
  }

  // Abrir el archivo de salida
  std::ofstream out(path.c_str());
  if (!out)
    throw std::runtime_error("no se pudo escribir '" + path + "'");

  // Una línea por celda, en orden de id: "<nombre> <tipo> <x> <y> <M|F>"
  // El nombre, el tipo y el estado vienen del netlist; la posición, de x e y
  for (int c = 0; c < netlist.num_cells(); c++) {
    const Cell &cell = netlist.cell(c);
    out << cell.name << ' ' << site_type_name(cell.type) << ' ' << x[c] << ' '
        << y[c] << ' ' << (cell.fixed ? 'F' : 'M') << '\n';
  }
}
