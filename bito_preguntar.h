#pragma once

#include <stdint.h>
#include <stdio.h>
#include "bito_fuente_numero.h"
#include "bito_menu.h"
#include "bito_objetos.h"
#include "bito_regalos.h"

// «Preguntar»: BITO cuenta cómo está, un dato por pantalla, con un número
// gigante, un dibujo y una barra.
namespace Preguntar {
using Objetos::Marco;
using Objetos::Punto;
using Objetos::Tela;

enum Ficha : uint8_t { NOMBRE, HAMBRE, ENERGIA, FELICIDAD, EDAD, MIMOS, REGALOS, DESPEDIDA, FICHAS };
constexpr uint32_t FICHA_MS = 4000, TECNICA_MS = 30000, APOYADO_MS = 3000;
constexpr int CARGANDO = -1;       // la energía no se puede medir enchufado

// Al final anuncia qué va a hacer, y lo hace. Elige entre lo que se puede, sin
// repetir lo de la última vez si hay otra cosa.
inline Menu::Evento elegirPlan(const Menu::Evento *opciones, int n, Menu::Evento anterior, uint32_t azar) {
  Menu::Evento sirve[4];
  int k = 0;
  for (int i = 0; i < n && k < 4; ++i)
    if (n == 1 || opciones[i] != anterior) sirve[k++] = opciones[i];
  return k ? sirve[azar % uint32_t(k)] : Menu::NADA;
}
inline const char *anuncio(Menu::Evento plan) {
  return plan == Menu::CANTAR ? "¡Ahora a cantar!" : plan == Menu::JUGAR ? "¡Ahora a jugar!"
         : plan == Menu::LIBRO ? "¡Ahora a leer!" : "Ahora voy a caminar";
}

struct Estado {
  bool activo = false, tecnica = false;
  bool cumple = false;             // terminó la charla: toca hacer el plan
  Menu::Evento plan = Menu::NADA;
  Ficha ficha = NOMBRE;
  uint32_t desde = 0, apoyo = 0;
  bool apoyado = false, largo = false;
  uint8_t cambios = 0;             // aumenta con cada respuesta nueva

  void empezar(uint32_t ahora, Menu::Evento queHara) {
    *this = Estado{};
    activo = true;
    plan = queHara;
    desde = ahora;
    cambios = 1;
  }
  void cerrar() { activo = tecnica = false; }
  void siguiente(uint32_t ahora) {
    if (ficha == DESPEDIDA || (ficha == REGALOS && plan == Menu::NADA)) {
      cumple = ficha == DESPEDIDA;
      return cerrar();
    }
    ficha = Ficha(ficha + 1);
    desde = ahora;
    ++cambios;
  }
  void actualizar(uint32_t ahora) {
    if (!activo || apoyado) return;
    const uint32_t dura = tecnica ? TECNICA_MS : FICHA_MS;
    if (ahora - desde < dura) return;
    if (tecnica) cerrar();
    else siguiente(ahora);
  }
  // Un toque adelanta; apoyado tres segundos abre la pantalla técnica.
  void dedo(uint32_t ahora, bool abajo) {
    if (!activo) return;
    if (abajo) {
      if (!apoyado) {
        apoyado = true;
        largo = false;
        apoyo = ahora;
      } else if (!largo && ahora - apoyo >= APOYADO_MS) {
        largo = true;
        tecnica = true;
        desde = ahora;
      }
      return;
    }
    if (!apoyado) return;
    apoyado = false;
    if (largo) return;
    if (tecnica) return cerrar();
    siguiente(ahora);
  }
};

// La batería da voltaje, no porcentaje. Curva típica de litio, de a cinco.
inline int energia(int mv) {
  static const int C[][2] = {{3350, 0}, {3500, 10}, {3600, 20}, {3680, 35}, {3740, 50}, {3820, 65},
                             {3920, 80}, {4020, 90}, {4120, 100}};
  if (mv <= C[0][0]) return 0;
  for (int i = 1; i < 9; ++i)
    if (mv < C[i][0]) {
      const int p = C[i - 1][1] + (C[i][1] - C[i - 1][1]) * (mv - C[i - 1][0]) / (C[i][0] - C[i - 1][0]);
      return (p + 2) / 5 * 5;
    }
  return 100;
}

// El hambre es un problema cuando sube. Lo demás, cuando baja.
inline uint32_t color(Ficha f, int valor) {
  if (f == EDAD) return 0xFFC84A;
  if (f == MIMOS) return 0xFF9CC4;
  if (f == REGALOS) return 0xFF8F87;
  const int malestar = f == HAMBRE ? valor : 100 - valor;
  return malestar >= 75 ? 0xF0605A : malestar >= 45 ? 0xFFB545 : 0x6ED08A;
}

inline const GlifoBito &cifra(int n) { return GLIFOS_NUMERO[n]; }

// Número centrado en x. Con porcentaje, el signo va en la letra del menú.
inline void numero(Tela &g, int valor, bool porciento, int centro, int base, uint16_t tinta) {
  if (valor > 999) {
    // Con cuatro cifras no entra: usa la letra del menú.
    char l[12];
    snprintf(l, sizeof(l), "%d", valor);
    Menu::texto(&g, l, centro - Menu::texto(nullptr, l, 0, 0, 0) / 2, base - 12, tinta);
    return;
  }
  char t[8];
  int n = 0, ancho = 0;
  for (int v = valor; n == 0 || v; v /= 10) t[n++] = char(v % 10);
  for (int i = 0; i < n; ++i) ancho += cifra(t[i]).avance;
  constexpr int SIGNO = 27;
  // «100%» va más junto para no pisar a BITO ni salirse.
  const int junta = porciento && n > 2 ? 6 : 0;
  ancho -= junta * n;
  int x = centro - (ancho + (porciento ? SIGNO : 0)) / 2;
  for (int i = n - 1; i >= 0; --i) {
    const GlifoBito &l = cifra(t[i]);
    int pixel = 0;
    for (int fila = 0; fila < l.alto; ++fila) {
      const int y = base + l.y + fila - g.origenY;
      for (int col = 0; col < l.ancho; ++col, ++pixel) {
        const int c = (PIXELES_NUMERO[l.offset + pixel / 4] >> (2 * (pixel % 4))) & 3, px = x + l.x + col;
        if (!c || y < 0 || y >= g.alto || px < 0 || px >= g.ancho) continue;
        uint16_t &p = g.pixeles[y * g.ancho + px];
        p = c == 3 ? tinta : Objetos::mezcla(p, tinta, c * 21);
      }
    }
    x += l.avance - junta;
  }
  if (!porciento) return;
  const Marco m(float(x) + 14.f, float(base) - 15.f);
  const Punto raya[] = {{6, -13}, {10, -13}, {-6, 14}, {-10, 14}};
  Objetos::forma(g, m, raya, 4, tinta);
  for (int l = -1; l <= 1; l += 2) Objetos::arco(g, m.x + 7.f * float(l), m.y + 7.5f * float(l), 4.6f, 3.4f, 0, 64, tinta);
}

inline void barra(Tela &g, int valor, uint16_t tinta) {
  constexpr float X0 = 112.f, X1 = 230.f, Y = 205.f, R = 10.f;
  auto capsula = [&](float a, float b, float r, uint16_t c) {
    const Punto p[] = {{a, Y - r}, {b, Y - r}, {b, Y + r}, {a, Y + r}};
    Objetos::rellenar(g, p, 4, c);
    Objetos::elipse(g, Marco(a, Y), 0, 0, r, r, c);
    Objetos::elipse(g, Marco(b, Y), 0, 0, r, r, c);
  };
  capsula(X0 + R, X1 - R, R, Objetos::color(0x2C4B59));
  if (valor <= 0) return;
  const float largo = (X1 - X0 - 2.f * R) * float(valor > 100 ? 100 : valor) / 100.f;
  capsula(X0 + R, X0 + R + largo, R - 2.5f, tinta);
}

inline void dibujo(Tela &g, Ficha f, int valor, float x, float y, float talla = 1.f) {
  const Marco m(x, y, 0.f, talla, talla);
  auto o = [&](float cx, float cy, float rx, float ry, uint32_t c) {
    Objetos::elipse(g, m, cx, cy, rx, ry, Objetos::color(c));
  };
  auto p4 = [&](float x0, float y0, float x1, float y1, uint32_t c) {
    const Punto p[] = {{x0, y0}, {x1, y0}, {x1, y1}, {x0, y1}};
    Objetos::forma(g, m, p, 4, Objetos::color(c));
  };
  if (f == HAMBRE) {
    // Manzana mordida.
    o(-7, 3, 15, 18, 0xC93A44), o(7, 3, 15, 18, 0xC93A44);
    o(-7.6f, 2, 13.6f, 16.4f, 0xEE5A5F), o(6.4f, 2, 13.6f, 16.4f, 0xEE5A5F);
    o(-12, -5, 3.6f, 5, 0xFFB0AE);
    o(23, -3, 8, 8, 0x102831), o(21, 8, 6.4f, 6.4f, 0x102831);
    const Punto cabo[] = {{-1, -13}, {2, -25}, {5, -24}, {2, -12}}, hoja[] = {{3, -17}, {8, -26}, {19, -26}, {13, -17}};
    Objetos::forma(g, m, cabo, 4, Objetos::color(0x8A5A3A));
    Objetos::forma(g, m, hoja, 4, Objetos::color(0x7DD36A));
  } else if (f == ENERGIA) {
    // Pila con un rayo.
    p4(-28, -15, 24, 15, 0xE8F1F4), p4(24, -6, 30, 6, 0xE8F1F4), p4(-24, -11, 20, 11, 0x21424F);
    const float lleno = 44.f * float(valor) / 100.f;
    if (lleno > 1.f) p4(-24, -11, -24 + lleno, 11, color(f, valor));
    const Punto rayo[] = {{2, -21}, {-11, 3}, {-3, 3}, {-7, 21}, {9, -4}, {1, -4}, {7, -21}};
    Objetos::forma(g, m, rayo, 7, Objetos::color(0xFFFFFF));
  } else if (f == FELICIDAD) {
    Regalos::icono(g, Regalos::CORAZON, x, y, 0.f, 1.35f);
  } else if (f == MIMOS) {
    // Una manito que acaricia, con dos corazones.
    for (int i = 0; i < 4; ++i) {
      const float dx = -15.f + 8.6f * float(i), alto = i == 0 ? 11.f : i == 3 ? 12.f : 15.f;
      o(dx, -7.f - (i == 1 || i == 2 ? 3.f : 0.f), 5.4f, alto, 0xE89A6B);
      o(dx, -7.f - (i == 1 || i == 2 ? 3.f : 0.f), 4.f, alto - 1.5f, 0xFFC79E);
    }
    o(15, 9, 6, 11.5f, 0xE89A6B), o(-2, 10, 17.5f, 15, 0xE89A6B);
    o(14, 9, 4.6f, 10, 0xFFC79E), o(-2, 9.5f, 16, 13.4f, 0xFFC79E);
    Regalos::icono(g, Regalos::CORAZON, x + 27.f * talla, y - 15.f * talla, 0.25f, 0.55f * talla);
    Regalos::icono(g, Regalos::CORAZON, x - 27.f * talla, y + 2.f * talla, -0.3f, 0.4f * talla);
  } else if (f == REGALOS) {
    const Marco r(x, y + 1.f, 0.f, 1.3f * talla, 1.3f * talla);
    Regalos::caja(g, r);
    Regalos::tapa(g, r);
  } else if (f == EDAD) {
    // Torta con una velita.
    p4(-2, -22, 2, -9, 0x7FCBF0), o(0, -26, 3.2f, 5, 0xFFB545), o(0, -25, 1.6f, 2.8f, 0xFFF3C4);
    p4(-25, 2, 25, 22, 0xF6C98C), p4(-25, 10, 25, 14, 0xE4555F), p4(-25, -6, 25, 4, 0xFF9CC4);
    o(-25, -1, 4, 5, 0xFF9CC4), o(25, -1, 4, 5, 0xFF9CC4), o(0, -7, 25, 4.4f, 0xFFC1DA);
    for (int i = 0; i < 5; ++i) o(-20.f + 10.f * float(i), 4.f, 4.6f, 4.f + float(i % 2) * 2.5f, 0xFF9CC4);
    o(0, 23, 30, 3.6f, 0xE8F1F4);
  }
}

// "unidad" va debajo del número en las cuentas. Sin ella, una barra.
inline void dibujar(Tela &g, Ficha f, int valor, const char *unidad, uint32_t ms,
                    Menu::Evento plan = Menu::NADA) {
  if (f == NOMBRE || f >= FICHAS) return;
  const uint16_t claro = Objetos::color(0xFFFBE9), tinta = Objetos::color(color(f, valor));
  if (f == DESPEDIDA) {
    // El dibujo de lo que viene, grande, sobre un disco claro.
    const float entra = ms < 300 ? 0.6f + 0.4f * float(ms) / 300.f : 1.f;
    const float talla = entra * (1.f + 0.05f * Objetos::seno64(int(ms / 22)));
    Objetos::elipse(g, Marco(171.f, 134.f), 0, 0, 56.f * entra, 56.f * entra, claro);
    Menu::icono(g, plan, 171.f, 134.f, 1.95f * talla);
    return;
  }
  if (f == ENERGIA && valor == CARGANDO) {
    // Cargando no hay número confiable: la pila se llena una y otra vez.
    const int sube = int(ms / 18 % 120);
    dibujo(g, f, sube > 100 ? 100 : sube, 171.f, 128.f, 1.5f);
    return;
  }
  dibujo(g, f, valor, 171.f, 79.f);
  numero(g, valor, !unidad, 171, 176, claro);
  if (unidad) Menu::texto(&g, unidad, 171 - Menu::texto(nullptr, unidad, 0, 0, 0) / 2, 214, tinta);
  else barra(g, valor, tinta);
}

// Pantalla técnica. Ocho renglones con la letra de los carteles.
inline void renglon(Tela &g, int i, const char *t, uint16_t tinta) {
  int x = 12;
  const int base = 30 + i * 27;
  while (*t) {
    const GlifoBito *l = nullptr;
    for (const auto &c : GLIFOS_BITO)
      if (!strncmp(t, c.utf8, strlen(c.utf8))) {
        l = &c;
        break;
      }
    if (!l) return;
    int pixel = 0;
    for (int fila = 0; fila < l->alto; ++fila) {
      const int y = base + l->y + fila - g.origenY;
      for (int col = 0; col < l->ancho; ++col, ++pixel) {
        const int c = (PIXELES_BITO[l->offset + pixel / 4] >> (2 * (pixel % 4))) & 3, px = x + l->x + col;
        if (!c || y < 0 || y >= g.alto || px < 0 || px >= g.ancho) continue;
        uint16_t &p = g.pixeles[y * g.ancho + px];
        p = c == 3 ? tinta : Objetos::mezcla(p, tinta, c * 21);
      }
    }
    x += l->avance;
    t += strlen(l->utf8);
  }
}
}  // namespace Preguntar
