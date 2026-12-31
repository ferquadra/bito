#pragma once

#include <stdint.h>
#include <string.h>
#include "bito_config.h"
#include "bito_fuente_menu.h"
#include "bito_objetos.h"
#include "bito_regalos.h"

// Menú de eventos. «-» lo abre y lo cierra, «+» pasa a la siguiente opción y un
// toque en cualquier lugar la elige. Para sumar una: una línea en OPCIONES, un
// dibujo en icono() y su caso en atenderPedido(), en el sketch.
namespace Menu {
using Objetos::Marco;
using Objetos::Punto;
using Objetos::Tela;

enum Evento : uint8_t { NADA, REGALO, CANTAR, TORMENTA, PLANTA, LIBRO };
struct Opcion { const char *texto; Evento evento; };
constexpr Opcion OPCIONES[] = {
  {"Regalo", REGALO},
  {"Cantar", CANTAR},
  {"Tormenta", TORMENTA},
  {"Planta", PLANTA},
  {"Libro", LIBRO},
};
constexpr int CUANTAS = sizeof(OPCIONES) / sizeof(OPCIONES[0]);
constexpr int VISIBLES = 5, ALTO = 48, LINEA = 3, TEXTO_X = 72;
constexpr uint32_t ESPERA_MS = 20000;

struct Estado {
  bool abierto = false;
  uint8_t indice = 0, primera = 0;
  uint32_t actividad = 0;

  void abrir(uint32_t ahora) {
    abierto = true;
    indice = primera = 0;
    actividad = ahora;
  }
  void cerrar() { abierto = false; }
  // Al llegar al final vuelve al principio. Si no entran todas, corre la lista.
  void siguiente(uint32_t ahora) {
    indice = uint8_t((indice + 1) % CUANTAS);
    if (indice < primera) primera = indice;
    if (indice >= primera + VISIBLES) primera = uint8_t(indice - VISIBLES + 1);
    actividad = ahora;
  }
  Evento elegir() {
    if (!abierto) return NADA;
    abierto = false;
    return OPCIONES[indice].evento;
  }
  // Sin uso se cierra solo.
  void actualizar(uint32_t ahora) {
    if (abierto && ahora - actividad >= ESPERA_MS) abierto = false;
  }
};

inline const GlifoBito *buscar(const char *t) {
  for (const auto &g : GLIFOS_MENU)
    if (!strncmp(t, g.utf8, strlen(g.utf8))) return &g;
  return nullptr;
}

// Devuelve el ancho. Con g nulo solo mide.
inline int texto(Tela *g, const char *t, int x, int base, uint16_t tinta) {
  const int desde = x;
  while (*t) {
    const GlifoBito *l = buscar(t);
    if (!l) return -1;
    if (g) {
      int pixel = 0;
      for (int fila = 0; fila < l->alto; ++fila) {
        const int y = base + l->y + fila - g->origenY;
        for (int col = 0; col < l->ancho; ++col, ++pixel) {
          const int c = (PIXELES_MENU[l->offset + pixel / 4] >> (2 * (pixel % 4))) & 3, px = x + l->x + col;
          if (!c || y < 0 || y >= g->alto || px < 0 || px >= g->ancho) continue;
          uint16_t &p = g->pixeles[y * g->ancho + px];
          p = c == 3 ? tinta : Objetos::mezcla(p, tinta, c * 21);
        }
      }
    }
    x += l->avance;
    t += strlen(l->utf8);
  }
  return x - desde;
}

inline void banda(Tela &g, int y0, int y1, uint16_t c) {
  for (int y = y0 < g.origenY ? g.origenY : y0; y < y1 && y < g.origenY + g.alto; ++y) {
    uint16_t *l = g.pixeles + (y - g.origenY) * g.ancho;
    for (int x = 0; x < g.ancho; ++x) l[x] = c;
  }
}

inline void icono(Tela &g, Evento e, float x, float y) {
  constexpr float K = 0.84f;
  const Marco m(x, y, 0.f, K, K);
  auto o = [&](float cx, float cy, float rx, float ry, uint32_t c) {
    Objetos::elipse(g, m, cx, cy, rx, ry, Objetos::color(c));
  };
  if (e == REGALO) {
    const Marco r(x, y + 1.f, 0.f, 0.8f, 0.8f);
    Regalos::caja(g, r);
    Regalos::tapa(g, r);
  } else if (e == CANTAR) {
    // Dos corcheas unidas y una suelta.
    const Punto barra[] = {{-12, -17}, {10, -22}, {10, -14}, {-12, -9}};
    const Punto pie1[] = {{-12, -14}, {-8.4f, -14}, {-8.4f, 12}, {-12, 12}}, pie2[] = {{6.4f, -18}, {10, -18}, {10, 7}, {6.4f, 7}};
    Objetos::forma(g, m, barra, 4, Objetos::color(0x7A56C8));
    Objetos::forma(g, m, pie1, 4, Objetos::color(0x7A56C8));
    Objetos::forma(g, m, pie2, 4, Objetos::color(0x7A56C8));
    o(-14, 12, 7, 5.6f, 0x7A56C8), o(4, 7, 7, 5.6f, 0x7A56C8);
    const Punto pie3[] = {{19, -4}, {22, -4}, {22, 14}, {19, 14}}, gancho[] = {{21, -4}, {27, 2}, {25, 7}, {21, 2}};
    Objetos::forma(g, m, pie3, 4, Objetos::color(0xE8549A));
    Objetos::forma(g, m, gancho, 4, Objetos::color(0xE8549A));
    o(17.5f, 15, 5, 4.2f, 0xE8549A);
  } else if (e == TORMENTA) {
    o(-9, -4, 10, 9, 0x6F8290), o(3, -9, 12, 11, 0x6F8290), o(13, -2, 9, 8, 0x6F8290), o(1, 1, 18, 6, 0x6F8290);
    o(-9, -6, 8, 7, 0x9DB0BD), o(3, -11, 10, 9, 0x9DB0BD), o(13, -4, 7, 6, 0x9DB0BD);
    const Punto rayo[] = {{4, 6}, {-5, 15}, {0, 15}, {-4, 24}, {8, 12}, {3, 12}, {9, 6}};
    Objetos::forma(g, m, rayo, 7, Objetos::color(0xFFC83D));
    for (int i = -1; i <= 1; i += 2) {
      const Punto gota[] = {{i * 13.f + 1.5f, 9}, {i * 13.f - 2.f, 18}, {i * 13.f + 1.f, 18}, {i * 13.f + 4.f, 9}};
      Objetos::forma(g, m, gota, 4, Objetos::color(0x4FA8E0));
    }
  } else if (e == PLANTA) {
    const Punto tallo[] = {{-1.6f, -12}, {1.6f, -12}, {1.6f, 8}, {-1.6f, 8}};
    Objetos::forma(g, m, tallo, 4, Objetos::color(0x4E8F45));
    const Punto izq[] = {{0, 3}, {-7, 1}, {-15, -5}, {-14, -9}, {-5, -7}};
    const Punto der[] = {{0, -1}, {7, -3}, {16, -9}, {14, -13}, {5, -11}};
    Objetos::forma(g, m, izq, 5, Objetos::color(0x6CBF5B));
    Objetos::forma(g, m, der, 5, Objetos::color(0x57A84B));
    o(0, -16, 8, 8, 0xD9414B), o(-2, -18.5f, 3, 2.4f, 0xFF9A98);
    const Punto maceta[] = {{-13, 8}, {13, 8}, {9, 24}, {-9, 24}}, borde[] = {{-15, 5}, {15, 5}, {15, 11}, {-15, 11}};
    Objetos::forma(g, m, maceta, 4, Objetos::color(0xC76B3F));
    Objetos::forma(g, m, borde, 4, Objetos::color(0xE08655));
  } else if (e == LIBRO) {
    for (int l = -1; l <= 1; l += 2) {
      const float s = float(l);
      const Punto hoja[] = {{0, -10}, {s * 10, -16}, {s * 20, -13}, {s * 20, 0}, {0, 0}};
      const Punto tapa[] = {{0, -7}, {s * 22, -11}, {s * 22, 13}, {0, 18}};
      const Punto cara[] = {{s * 1.5f, -4}, {s * 20, -8}, {s * 20, 10.5f}, {s * 1.5f, 14.5f}};
      Objetos::forma(g, m, hoja, 5, Objetos::color(0xF3E3BE));
      Objetos::forma(g, m, tapa, 4, Objetos::color(0x377FB2));
      Objetos::forma(g, m, cara, 4, Objetos::color(0x4FA3D9));
    }
    Punto p[10];
    for (int i = 0; i < 10; ++i) {
      const float a = float(i) * float(M_PI) / 5.f - float(M_PI) / 2.f, r = i & 1 ? 2.8f : 6.4f;
      p[i] = {-11.f + r * cosf(a), 2.f + r * sinf(a)};
    }
    Objetos::forma(g, m, p, 10, Objetos::color(0xFFE7A0));
  }
}

inline void dibujar(Tela &g, const Estado &e) {
  const uint16_t papel = Objetos::color(0xFFFBE9), tinta = Objetos::color(0x15323F);
  const uint16_t fuerte = Objetos::color(0x17506A), raya = Objetos::color(0x8FA9AC);
  const uint16_t claro = Objetos::color(0xFFFFFF);
  banda(g, 0, 240, papel);
  for (int i = 0; i < VISIBLES && e.primera + i < CUANTAS; ++i) {
    const Opcion &o = OPCIONES[e.primera + i];
    const int y = i * ALTO;
    const bool elegida = e.primera + i == e.indice;
    if (elegida) banda(g, y, y + ALTO, fuerte);
    if (i) banda(g, y - LINEA / 2 - 1, y - LINEA / 2 - 1 + LINEA, raya);
    if (elegida) {
      // Fondo claro detrás del dibujo, para que se vea igual de bien.
      Objetos::elipse(g, Marco(34.f, float(y + ALTO / 2)), 0, 0, 24.5f, 22.f, papel);
    }
    icono(g, o.evento, 34.f, float(y + ALTO / 2 - 2));
    texto(&g, o.texto, TEXTO_X, y + 35, elegida ? claro : tinta);
  }
  // Si hay más opciones que lugar, una marca al costado muestra por dónde va.
  if (CUANTAS > VISIBLES) {
    const int largo = 240 * VISIBLES / CUANTAS, desde = 240 * e.primera / CUANTAS;
    for (int y = desde; y < desde + largo; ++y) {
      if (y < g.origenY || y >= g.origenY + g.alto) continue;
      uint16_t *l = g.pixeles + (y - g.origenY) * g.ancho;
      for (int x = 235; x < 239; ++x) l[x] = raya;
    }
  }
}
}  // namespace Menu
