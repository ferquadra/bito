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

enum Evento : uint8_t { NADA, REGALO, CANTAR, TORMENTA, PLANTA, LIBRO, PREGUNTAR, JUGAR, SIESTA,
                       BANO, CAMINAR, NAVE, ESTRELLITA };   // CAMINAR no está en el menú: lo elige él al final de Preguntar
struct Opcion { const char *texto; Evento evento; };
constexpr Opcion OPCIONES[] = {
  {"Preguntar", PREGUNTAR},
  {"Regalo", REGALO},
  {"Nave", NAVE},
  {"Cantar", CANTAR},
  {"Planta", PLANTA},
  // Segunda página
  {"Libro", LIBRO},
  {"Estrellita", ESTRELLITA},
  {"Tormenta", TORMENTA},
  {"Jugar", JUGAR},
  {"Siesta", SIESTA},
  // Tercera página
  {"Baño", BANO},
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
  // De a cinco por página: al pasar la quinta cambia la página entera, y al
  // final de la última vuelve a la primera.
  void siguiente(uint32_t ahora) {
    indice = uint8_t((indice + 1) % CUANTAS);
    primera = uint8_t(indice / VISIBLES * VISIBLES);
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

inline void icono(Tela &g, Evento e, float x, float y, float talla = 1.f) {
  const float K = 0.84f * talla;
  const Marco m(x, y, 0.f, K, K);
  auto o = [&](float cx, float cy, float rx, float ry, uint32_t c) {
    Objetos::elipse(g, m, cx, cy, rx, ry, Objetos::color(c));
  };
  if (e == REGALO) {
    const Marco r(x, y + 1.f, 0.f, 0.8f, 0.8f);
    Regalos::caja(g, r);
    Regalos::tapa(g, r);
  } else if (e == NAVE) {
    o(0, -7, 12, 12, 0x3E6D86), o(0, -7, 10.5f, 10.5f, 0x8FDDE8), o(0, -5, 5.5f, 6.5f, 0x6DBB4A);
    o(-2.2f, -6.5f, 1.3f, 1.9f, 0x173322), o(2.2f, -6.5f, 1.3f, 1.9f, 0x173322);
    o(0, 4, 24, 8, 0x4A3F78), o(0, 3, 22, 6.2f, 0xA58AE8);
    o(-13, 4, 2.2f, 2, 0xFFD34D), o(0, 5.5f, 2.2f, 2, 0xFF7A6B), o(13, 4, 2.2f, 2, 0xFFD34D);
  } else if (e == ESTRELLITA) {
    const Punto pie = m.llevar(-15, 22), arde = m.llevar(5, -7);
    Objetos::linea(g, pie, arde, 3.6f * K, Objetos::color(0x7A8290));
    for (int i = 0; i < 10; ++i) {
      const int a = i * 64 / 10 + 2;
      const float l = i & 1 ? 12.f : 17.f;
      Objetos::linea(g, arde, {arde.x + K * l * Objetos::coseno64(a), arde.y + K * l * Objetos::seno64(a)}, 2.4f * K,
                     Objetos::color(i & 1 ? 0xE8642C : 0xF2A51E));
    }
    o(5, -7, 4.5f, 4.5f, 0xFFC93C);
  } else if (e == PREGUNTAR) {
    // Globo con signo de pregunta.
    const Punto cola[] = {{-10, 8}, {2, 12}, {-13, 23}};
    Objetos::forma(g, m, cola, 3, Objetos::color(0x2FA58B));
    o(0, -3, 21, 17, 0x2FA58B);
    texto(&g, "?", int(x) - texto(nullptr, "?", 0, 0, 0) / 2, int(y) + 9, Objetos::color(0xFFFFFF));
  } else if (e == JUGAR) {
    o(0, 0, 19, 19, 0xD9573F), o(0, 0, 17.4f, 17.4f, 0xFFF6E6);
    for (int i = 0; i < 3; ++i) {
      static const uint32_t GAJO[3] = {0xF2694E, 0xFFC24B, 0x4FA8E0};
      Punto p[8] = {{0, 0}};
      for (int k = 0; k < 7; ++k) {
        const float a = float(i) * 2.0944f + 0.35f + float(k) * 0.1745f;
        p[k + 1] = {17.4f * cosf(a), 17.4f * sinf(a)};
      }
      Objetos::forma(g, m, p, 8, Objetos::color(GAJO[i]));
    }
    o(0, 0, 4.4f, 4.4f, 0xFFFFFF);
  } else if (e == SIESTA) {
    Punto luna[22];
    for (int i = 0; i < 12; ++i) {
      const float a = 0.5f + float(i) * 4.2f / 11.f;
      luna[i] = {-3.f + 18.f * cosf(a), 1.f + 18.f * sinf(a)};
    }
    for (int i = 0; i < 10; ++i) {
      const float a = 4.35f - float(i) * 3.2f / 9.f;
      luna[12 + i] = {4.f + 13.5f * cosf(a), -3.5f + 13.5f * sinf(a)};
    }
    Objetos::forma(g, m, luna, 22, Objetos::color(0xF2B632));
    for (int i = 0; i < 2; ++i) {
      const float t = i ? 5.f : 7.f, zx = i ? 18.f : 7.f, zy = i ? -17.f : -3.f;
      const Punto z[] = {{zx - t, zy - t}, {zx + t, zy - t}, {zx + t, zy - t + 3}, {zx - t + 4.5f, zy + t - 3},
                         {zx + t, zy + t - 3}, {zx + t, zy + t}, {zx - t, zy + t}, {zx - t, zy + t - 3},
                         {zx + t - 4.5f, zy - t + 3}, {zx - t, zy - t + 3}};
      Objetos::forma(g, m, z, 10, Objetos::color(0x5E7FC4));
    }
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
  } else if (e == CAMINAR) {
    // Dos huellas, una adelante de la otra.
    for (int l = -1; l <= 1; l += 2) {
      const float s = float(l), px = s * 10.5f, py = s * -5.f;
      const uint32_t c = l < 0 ? 0xE8834A : 0x2FA58B;
      o(px, py - 1, 7.f, 8.5f, c), o(px - s * 1.f, py + 10, 5.4f, 6.5f, c);
      for (int i = 0; i < 4; ++i)
        o(px + s * (-5.6f + 3.9f * float(i)), py - 13.2f + 0.55f * float(i * i), 2.5f - 0.22f * float(i), 2.9f - 0.22f * float(i), c);
    }
  } else if (e == BANO) {
    // Inodoro de frente, con la tapa levantada.
    auto caja = [&](float x0, float y0, float x1, float y1, uint32_t c) {
      const Punto p[] = {{x0, y0}, {x1, y0}, {x1, y1}, {x0, y1}};
      Objetos::forma(g, m, p, 4, Objetos::color(c));
    };
    caja(-15, -24, 15, -8, 0x7FA9BC), caja(-13, -22, 13, -8, 0xD6EAF2), caja(-17, -26, 17, -21, 0x7FA9BC);
    caja(7, -18, 11, -15, 0xF2B632);
    const Punto pieOscuro[] = {{-11, 8}, {11, 8}, {13, 24}, {-13, 24}}, pie[] = {{-9, 8}, {9, 8}, {10.5f, 22}, {-10.5f, 22}};
    Objetos::forma(g, m, pieOscuro, 4, Objetos::color(0x7FA9BC));
    Objetos::forma(g, m, pie, 4, Objetos::color(0xD6EAF2));
    o(0, 3, 20, 12.5f, 0x7FA9BC), o(0, 2, 18, 10.5f, 0xF4FBFF), o(0, 1.5f, 12, 6.5f, 0x7FA9BC), o(0, 2.5f, 10.5f, 5, 0x4FA8E0);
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
    // Si la página no se llena, también cierra la última opción.
    if (i + 1 < VISIBLES && e.primera + i + 1 == CUANTAS)
      banda(g, y + ALTO - LINEA / 2 - 1, y + ALTO - LINEA / 2 - 1 + LINEA, raya);
    icono(g, o.evento, 34.f, float(y + ALTO / 2 - 2));
    texto(&g, o.texto, TEXTO_X, y + 35, elegida ? claro : tinta);
  }
  // Un punto por página, con la actual más grande.
  constexpr int PAGINAS = (CUANTAS + VISIBLES - 1) / VISIBLES;
  for (int p = 0; p < PAGINAS && PAGINAS > 1; ++p) {
    const bool actual = p == e.primera / VISIBLES;
    const Marco m(230.f, 120.f + (float(p) - float(PAGINAS - 1) / 2.f) * 15.f);
    Objetos::elipse(g, m, 0, 0, 6.2f, 6.2f, papel);
    Objetos::elipse(g, m, 0, 0, actual ? 5.f : 3.2f, actual ? 5.f : 3.2f, actual ? Objetos::color(0xE8834A) : raya);
  }
}
}  // namespace Menu
