/**
 * @file grid.hpp
 * @brief Arquitectura física de la FPGA.
 *
 * @author Daniel Sáenz
 * @author Brandon Jiménez
 * @date 12 de noviembre de 2026
 */
#ifndef GRID_HPP
#define GRID_HPP

#include <vector>

#include "types.hpp"

/**
 * @brief Grid de la FPGA: tipo de recurso de cada sitio (x, y).
 *
 * Las coordenadas son tienen a x en [0, ancho) y y en [0, alto).
 * Los sitios que no aparecen en el .sitemap quedan como INVALID.
 *
 * El grid describe el hardware, no la colocación: se llena una vez al leer el
 * .sitemap y no cambia durante el placement. Qué celda ocupa cada sitio lo
 * guarda Placement.
 */
class Grid {
public:
  /**
   * @brief Crea un grid con todos los sitios INVALID.
   * @param width Ancho (cantidad de columnas).
   * @param height Alto (cantidad de filas).
   */
  Grid(int width, int height);

  /**
   * @brief Ancho del grid.
   * @return Cantidad de columnas.
   */
  int width() const { return width_; }

  /**
   * @brief Alto del grid.
   * @return Cantidad de filas.
   */
  int height() const { return height_; }

  /**
   * @brief Indica si (x, y) está dentro del grid.
   * @param x Coordenada x (columna) del sitio.
   * @param y Coordenada y (fila) del sitio.
   * @return true si el sitio está dentro del grid.
   */
  bool in_bounds(int x, int y) const {
    return x >= 0 && x < width_ && y >= 0 && y < height_;
  }

  /**
   * @brief Índice único de un sitio: y * ancho + x.
   * @param x Coordenada x (columna) del sitio.
   * @param y Coordenada y (fila) del sitio.
   * @return Índice del sitio, entre 0 y ancho * alto - 1.
   */
  int site_index(int x, int y) const { return y * width_ + x; }

  /**
   * @brief Tipo del sitio (x, y).
   * @param x Coordenada x (columna) del sitio.
   * @param y Coordenada y (fila) del sitio.
   * @return Tipo del sitio.
   */
  SiteType type_at(int x, int y) const { return types_[site_index(x, y)]; }

  /**
   * @brief Asigna el tipo del sitio (x, y).
   * @param x Coordenada x (columna) del sitio.
   * @param y Coordenada y (fila) del sitio.
   * @param t Tipo de sitio a asignar.
   */
  void set_type(int x, int y, SiteType t) { types_[site_index(x, y)] = t; }

  /** @brief Llena las listas de sitios por tipo que devuelve sites_of(). */
  void build_site_lists();

  /**
   * @brief Sitios de un tipo dado.
   * @param t Tipo de sitio.
   * @return Índices de sitio de ese tipo, en orden ascendente.
   */
  const std::vector<int> &sites_of(SiteType t) const {
    return sites_by_type_[t];
  }

private:
  int width_;                   ///< Ancho del grid.
  int height_;                  ///< Alto del grid.
  std::vector<SiteType> types_; ///< Tipo de cada sitio, por índice de sitio.
  std::vector<int>
      sites_by_type_[NUM_SITE_TYPES]; ///< Índices de sitio agrupados por tipo.
};

#endif
