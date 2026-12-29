#pragma once

#include <stdlib.h>
#include "bito_merienda.h"
#include "bito_objetos.h"

// Plantas de la merienda. Cada una crece por partes: maceta, tallo, hojas,
// flores y fruto. Mismas primitivas suavizadas que los juguetes.
namespace Plantas {
using namespace Objetos;
using namespace Merienda;

inline float rampa(float g, float a, float b) { return Juegos::suave((g - a) / (b - a)); }
// Aparece con un pequeño rebote.
inline float brote(float g, float a, float b) {
  float u = Juegos::clampf((g - a) / (b - a), 0, 1);
  if (u <= 0) return 0;
  const float v = u - 1;
  return 1 + 2.2f * v * v * v + 1.2f * v * v;
}
struct Hojita {
  float x, y, giro, largo, ancho;
};
inline void hojita(Tela &g, const Marco &m, Hojita h, float e, uint32_t c, uint32_t nervio) {
  if (e < .05f) return;
  Punto q[16];
  int n = 0;
  const float L = h.largo * e, A = h.ancho * e;
  Punto r[16];
  curva(r, n, {0, 0}, {L * .35f, -A * 1.15f}, {L, 0}, 7);
  curva(r, n, {L, 0}, {L * .35f, A * 1.15f}, {0, 0}, 7);
  const float cs = cosf(h.giro), sn = sinf(h.giro);
  for (int i = 0; i < n; i++)
    q[i] = m.llevar(h.x + r[i].x * cs - r[i].y * sn, h.y + r[i].x * sn + r[i].y * cs);
  rellenar(g, q, n, color(c));
  if (L > 9)
    linea(g, m.llevar(h.x + L * .1f * cs, h.y + L * .1f * sn),
          m.llevar(h.x + L * .75f * cs, h.y + L * .75f * sn), 1.3f, color(nervio));
}
// Fruto grande que se toca. (x, y) en pantalla.
inline void fruto(Tela &g, int especie, float x, float y, float r) {
  if (r < 1.5f) return;
  const Marco m(x, y, 0, r / 12.f, r / 12.f);
  auto cab = [&](float px, float py, float gx, float l) {
    hojita(g, m, {px, py, gx, l, 3.6f}, 1, 0x9EDC58, 0x5E9E3C);
  };
  if (especie == MANZANO) {
    elipse(g, m, -3.6f, 0, 9.6f, 11.8f, color(0x9A2230));
    elipse(g, m, 3.6f, 0, 9.6f, 11.8f, color(0x9A2230));
    elipse(g, m, -3.6f, 0, 8.4f, 10.6f, color(0xE8404C));
    elipse(g, m, 3.6f, 0, 8.4f, 10.6f, color(0xE8404C));
    linea(g, m.llevar(0, -8), m.llevar(1.5f, -15), 2.2f, color(0x6B3F28));
    cab(1, -13, -.45f, 10);
    elipse(g, m, -6, -4, 2.6f, 3.8f, color(0xFFB0A8));
  } else if (especie == FRUTILLA) {
    Punto p[20];
    int n = 0;
    curva(p, n, {0, 14}, {-13, 5}, {-11, -5}, 6);
    curva(p, n, {-11, -5}, {-6, -12}, {0, -9}, 4);
    curva(p, n, {0, -9}, {6, -12}, {11, -5}, 4);
    curva(p, n, {11, -5}, {13, 5}, {0, 14}, 6);
    const Marco b(x, y, 0, r / 12.f * 1.11f, r / 12.f * 1.09f);
    forma(g, b, p, n, color(0xA01F35));
    forma(g, m, p, n, color(0xF23B4F));
    const float s[][2] = {{-6, -3}, {0, -3}, {6, -3}, {-3.4f, 2.5f}, {3.4f, 2.5f}, {0, 8}};
    for (auto &k : s) elipse(g, m, k[0], k[1], 1.1f, 1.6f, color(0xFFE08A));
    for (int i = -2; i <= 2; i++)
      hojita(g, m,
             {0, -9,
              1.57f + i * .72f -
                  (i < 0   ? .35f
                   : i > 0 ? -.35f
                           : 0),
              8, 3.2f},
             1, 0x7CC84A, 0x5E9E3C);
    linea(g, m.llevar(0, -9), m.llevar(0, -15), 2, color(0x5E9E3C));
  } else if (especie == BANANO) {
    for (int i = 0; i < 3; i++) {
      Punto p[14];
      int n = 0;
      const float a = -6.5f + i * 6.f;
      curva(p, n, {0, -13}, {a - 7, 0}, {a + 1.5f, 13}, 7);
      curva(p, n, {a + 1.5f, 13}, {a + 1.8f, 1}, {2.5f, -13}, 7);
      Punto o[14];
      for (int k = 0; k < n; k++) o[k] = {p[k].x * 1.13f, p[k].y * 1.09f};
      forma(g, m, o, n, color(0xA8761C));
      forma(g, m, p, n, color(i == 1 ? 0xFFE066 : 0xFFD23F));
      elipse(g, m, a + 1, 12.2f, 1.5f, 1.5f, color(0x6B4A1E));
    }
    elipse(g, m, 1, -13, 3.2f, 2.6f, color(0x8A6A24));
  } else if (especie == PARRA) {
    linea(g, m.llevar(0, -9), m.llevar(1, -16), 2.2f, color(0x7A5230));
    const float u[][2] = {{-8, -6}, {0, -7},       {8, -6},      {-4.4f, 0}, {4.4f, 0},
                          {0, 1},   {-3.6f, 6.5f}, {3.6f, 6.5f}, {0, 12}};
    for (auto &k : u) elipse(g, m, k[0], k[1], 5.6f, 5.6f, color(0x4B2A73));
    for (auto &k : u) {
      elipse(g, m, k[0], k[1], 4.6f, 4.6f, color(0x9A5FD0));
      elipse(g, m, k[0] - 1.5f, k[1] - 1.7f, 1.3f, 1.3f, color(0xDDBEFF));
    }
  } else {
    elipse(g, m, 0, 1, 9.6f, 12.2f, color(0x8E1F52));
    elipse(g, m, 0, 1, 8.4f, 11, color(0xE84585));
    for (int i = -1; i <= 1; i++) {
      elipse(g, m, i * 5.f, -9.5f + abs(i) * 1.8f, 2.4f, 2.4f, color(0xFFC2DA));
    }
    const float s[][2] = {{-3.6f, -1}, {3.6f, -1}, {0, 4}, {-3, 8}, {3.4f, 8}};
    for (auto &k : s) elipse(g, m, k[0], k[1], 1, 1, color(0xFFE08A));
    elipse(g, m, -5, -1.5f, 1.5f, 3.4f, color(0xFF9CC4));
  }
}
// gr: crecimiento de 0 a 1. v: inclinación por el vaivén. x0: columna donde
// empieza la tela. talla: 1, o menos mientras se retira.
inline void dibujarPlanta(Tela &g, int especie, float gr, float v, uint16_t sombra, float x0,
                          float talla = 1.f) {
  const float bx = MACETA_X - x0, suelo = MACETA_Y, A = ALTO;
  static const uint32_t mac[][3] = {{0xE08850, 0xA85A30, 0xF7B27A},
                                    {0xF2C14B, 0xB8862A, 0xFFE08F},
                                    {0xA58BE8, 0x6B53A8, 0xCDBDFF},
                                    {0x5AA9E0, 0x2F6FA0, 0x9AD2F7},
                                    {0xE77BA6, 0xA8487A, 0xFFB6D2}};
  const uint32_t *c = mac[especie];
  const float pm = brote(gr, 0, .12f) * talla;
  if (pm < .05f) return;
  const float borde = suelo - 25.f * talla;
  elipse(g, Marco(bx, suelo + 1), 0, 0, 24 * pm, 4, sombra);
  const Marco m(bx, borde, v, talla, talla);
  auto H = [&](float x, float y, float a, float l, float w, float e, uint32_t cc, uint32_t nn) {
    hojita(g, m, {x, y * A, a, l, w}, e, cc, nn);
  };
  if (especie == MANZANO) {
    const float tr = rampa(gr, .12f, .45f);
    const Punto q[] = {{-5.5f, 0}, {-3.4f, -50 * A * tr}, {3.4f, -50 * A * tr}, {5.5f, 0}};
    if (tr > .02f) {
      forma(g, m, q, 4, color(0x8A5A3A));
      linea(g, m.llevar(-1.5f, -3), m.llevar(-1, -40 * A * tr), 1.4f, color(0xB07C52));
    }
    const float k[][4] = {{-19, -58, 17, .36f}, {19, -58, 17, .42f}, {0, -80, 20, .5f},
                          {-11, -72, 17, .46f}, {12, -72, 17, .5f},  {0, -60, 20, .4f}};
    for (auto &n : k) {
      float e = brote(gr, n[3], n[3] + .25f);
      if (e > .05f) elipse(g, m, n[0], n[1] * A, n[2] * e + 1.6f, n[2] * e + 1.6f, color(0x2E7440));
    }
    for (auto &n : k) {
      float e = brote(gr, n[3], n[3] + .25f);
      if (e > .05f) elipse(g, m, n[0], n[1] * A, n[2] * e, n[2] * e, color(0x4FA852));
    }
    const float l[][3] = {{-13, -79, 7}, {5, -88, 8}, {-23, -62, 5}, {17, -74, 6}};
    for (auto &n : l) {
      float e = brote(gr, .62f, .8f);
      if (e > .05f) elipse(g, m, n[0], n[1] * A, n[2] * e * 1.2f, n[2] * e * .8f, color(0x7CCB62));
    }
    const float a[][2] = {{17, -56}, {-20, -52}, {12, -83}};
    for (auto &n : a) {
      float e = brote(gr, .78f, .92f);
      if (e > .1f) {
        elipse(g, m, n[0], n[1] * A, 4.8f * e, 4.8f * e, color(0x9A2230));
        elipse(g, m, n[0], n[1] * A, 3.8f * e, 3.8f * e, color(0xE8404C));
      }
    }
  } else if (especie == FRUTILLA) {
    const float e = brote(gr, .14f, .5f), e2 = brote(gr, .3f, .65f);
    const float hs[][3] = {{-2.85f, 34, 11}, {-.3f, 34, 11},  {-2.45f, 39, 12},
                           {-.7f, 39, 12},   {-2.0f, 40, 12}, {-1.15f, 40, 12}};
    int i = 0;
    for (auto &h : hs) {
      H(0, 0, h[0], h[1], h[2], i < 2 ? e : e2, i % 2 ? 0x58B04C : 0x479C46, 0x2E7440);
      i++;
    }
    H(0, -2, -1.57f, 30, 12, e2, 0x74C957, 0x3F8A44);
    const float fl[][2] = {{-23, -33}, {22, -36}, {3, -47}};
    for (auto &f : fl) {
      float z = brote(gr, .6f, .78f);
      if (z > .1f) {
        for (int k = 0; k < 5; k++)
          elipse(g, m, f[0] + 4.6f * z * coseno64(k * 64 / 5), f[1] * A + 4.6f * z * seno64(k * 64 / 5),
                 3.6f * z, 3.6f * z, 0xFFFF);
        elipse(g, m, f[0], f[1] * A, 2.7f * z, 2.7f * z, color(0xFFCA54));
      }
    }
    float z = brote(gr, .78f, .92f);
    if (z > .1f) {
      Punto a = m.llevar(-25, -3), b = m.llevar(25, -1);
      linea(g, m.llevar(-8, -6), {a.x, a.y - 5}, 1.8f, color(0x3F8A44));
      linea(g, m.llevar(8, -6), {b.x, b.y - 5}, 1.8f, color(0x3F8A44));
      fruto(g, FRUTILLA, a.x, a.y + 4, 7 * z * talla);
      fruto(g, FRUTILLA, b.x, b.y + 5, 6.4f * z * talla);
    }
  } else if (especie == BANANO) {
    const float tr = rampa(gr, .12f, .5f);
    const int n = 8;
    Punto q[18];
    auto ej = [&](float u) { return Punto{9 * u * u, -72 * A * u * tr}; };
    if (tr > .03f) {
      for (int i = 0; i <= n; i++) {
        float u = float(i) / n;
        Punto e = ej(u);
        float w = 6.2f - 2.4f * u;
        q[i] = {e.x - w, e.y};
        q[2 * n + 1 - i] = {e.x + w, e.y};
      }
      forma(g, m, q, 2 * n + 2, color(0xA9824E));
      for (int i = 1; i < 7; i++) {
        Punto e = ej(i / 7.f);
        float w = 5.4f - 2 * i / 7.f;
        linea(g, m.llevar(e.x - w, e.y + 1), m.llevar(e.x + w, e.y - 1), 1.6f, color(0x7A5A34));
      }
    }
    const float f[][3] = {{-2.98f, 38, 13}, {-.16f, 33, 13}, {-2.45f, 39, 14},
                          {-.7f, 35, 14},   {-2.0f, 33, 12}, {-1.2f, 32, 12}};
    int i = 0;
    for (auto &h : f) {
      float e = brote(gr, .42f + .04f * i, .7f + .03f * i);
      // hoja que cae: dos tramos
      if (e > .05f) {
        Punto r[20];
        int k = 0;
        float L = h[1] * e, cs = cosf(h[0]), sn = sinf(h[0]);
        Punto t0{9, -72 * A * tr}, t1{9 + L * cs, -72 * A * tr + L * sn + L * .5f};
        Punto mid{9 + L * .55f * cs, -72 * A * tr + L * .62f * sn - 10 * e};
        Punto mi2{mid.x + (cs > 0 ? -2.f : 2.f), mid.y + h[2] * 1.7f * e};
        curva(r, k, t0, mid, t1, 8);
        curva(r, k, t1, mi2, t0, 8);
        Punto o[20];
        forma(g, m, r, k, color(i % 2 ? 0x4FB054 : 0x3D9A4C));
        Punto a = m.llevar(t0.x, t0.y),
              b = m.llevar((t0.x + 2 * mid.x + t1.x) / 4, (t0.y + 2 * mid.y + t1.y) / 4 + 2);
        linea(g, a, b, 1.3f, color(0x9EDC78));
      }
      i++;
    }
  } else if (especie == PARRA) {
    const float tr = rampa(gr, .1f, .3f);
    for (int s = -1; s <= 1; s += 2)
      linea(g, m.llevar(s * 13, 2), m.llevar(s * 17, -86 * A * tr), 3.4f, color(0xB98A58));
    for (int k = 0; k < 3; k++) {
      float y = -26 - 27 * k;
      float e = rampa(gr, .2f + .05f * k, .32f + .05f * k);
      if (e > .05f)
        linea(g, m.llevar(-15 - k * .8f, y * A), m.llevar((-15 - k * .8f) + (30 + 1.6f * k) * e, y * A), 2.8f,
              color(0xD2A56E));
    }
    const float vi = rampa(gr, .28f, .72f);
    Punto an{0, 0};
    for (int k = 1; k <= 22; k++) {
      float u = k / 22.f;
      if (u > vi) break;
      Punto b{15 * sinf(u * 9.5f), -88 * A * u};
      linea(g, m.llevar(an.x, an.y), m.llevar(b.x, b.y), 3, color(0x4A8A3C));
      an = b;
    }
    const float h[][3] = {{-17, -20, .0f},  {16, -32, .1f}, {-18, -47, .2f}, {18, -60, .28f},
                          {-15, -74, .36f}, {13, -86, .4f}, {-3, -90, .42f}};
    for (auto &n : h) {
      float e = brote(gr, .36f + n[2], .56f + n[2]);
      if (e < .05f) continue;
      const float x = n[0], y = n[1] * A;
      uint32_t cc = n[0] < 0 ? 0x5DB34E : 0x71C75A;
      elipse(g, m, x, y, 10.2f * e, 8.6f * e, color(0x2E7440));
      elipse(g, m, x - 5 * e, y + 3 * e, 6 * e, 6 * e, color(0x2E7440));
      elipse(g, m, x + 5 * e, y + 3 * e, 6 * e, 6 * e, color(0x2E7440));
      elipse(g, m, x, y, 9 * e, 7.4f * e, color(cc));
      elipse(g, m, x - 5 * e, y + 3 * e, 4.8f * e, 4.8f * e, color(cc));
      elipse(g, m, x + 5 * e, y + 3 * e, 4.8f * e, 4.8f * e, color(cc));
      linea(g, m.llevar(x, y - 5 * e), m.llevar(x, y + 6 * e), 1.2f, color(0xB4EC8E));
    }
  } else {
    const float e = brote(gr, .12f, .55f), b = brote(gr, .42f, .75f);
    auto col = [&](float x, float y0, float y1, float r) {
      for (int k = 0; k < 2; k++) {
        float q = k ? r - 1.7f : r;
        uint16_t cc = color(k ? 0x55B667 : 0x2B7048);
        Punto p2[36];
        int n = 0;
        for (int i = 0; i <= 16; i++)
          p2[n++] = {x + q * coseno64(32 + i * 2), y1 + r + q * seno64(32 + i * 2)};
        p2[n++] = {x + q, y0};
        p2[n++] = {x - q, y0};
        forma(g, m, p2, n, cc);
      }
    };
    if (b > .08f) {
      for (int s = -1; s <= 1; s += 2) {
        float y = (s < 0 ? -34 : -26) * A;
        linea(g, m.llevar(s * 8, y), m.llevar(s * (10 + 14 * b), y), 13, color(0x2B7048));
      }
      col(-25 * b, -30 * A, -34 * A - 24 * b, 7.5f);
      col(25 * b, -22 * A, -26 * A - 22 * b, 7.5f);
      for (int s = -1; s <= 1; s += 2) {
        float y = (s < 0 ? -34 : -26) * A;
        linea(g, m.llevar(s * 6, y), m.llevar(s * (8 + 15 * b), y), 9.6f, color(0x55B667));
      }
    }
    if (e > .08f) {
      col(0, 2, -72 * A * e, 14);
      for (int s = -1; s <= 1; s++)
        linea(g, m.llevar(s * 6, -2), m.llevar(s * 5.4f, -62 * A * e + abs(s) * 4), 1.5f, color(0x8ADB8A));
      for (int k = 0; k < 5; k++)
        for (int s = -1; s <= 1; s += 2) {
          float y = (-10 - 12 * k) * A * e;
          linea(g, m.llevar(s * 3 - 1.5f, y), m.llevar(s * 3 + 1.5f, y - 1), 1.2f, color(0xF4FBD8));
        }
    }
    float z = brote(gr, .7f, .85f);
    if (z > .1f)
      for (int s = -1; s <= 1; s += 2) {
        float x = s * 25, y = (s < 0 ? -58 : -48) * A;
        for (int k = 0; k < 5; k++)
          elipse(g, m, x + 4 * z * coseno64(k * 64 / 5), y + 4 * z * seno64(k * 64 / 5), 3.4f * z, 3.4f * z,
                 color(0xFF8FBE));
        elipse(g, m, x, y, 2.4f * z, 2.4f * z, color(0xFFE08A));
      }
  }
  // Maceta delante del tallo.
  const Marco pt(bx, suelo, 0, pm, pm);
  const Punto cu[] = {{-19, -24}, {19, -24}, {14.5f, 1}, {-14.5f, 1}},
              cb[] = {{-20.4f, -24}, {20.4f, -24}, {15.8f, 2.4f}, {-15.8f, 2.4f}};
  const Punto bo[] = {{-23, -29}, {23, -29}, {23, -20}, {-23, -20}},
              bb[] = {{-24.3f, -30.3f}, {24.3f, -30.3f}, {24.3f, -18.8f}, {-24.3f, -18.8f}},
              br[] = {{-15.5f, -19}, {-10.5f, -19}, {-8.5f, -1}, {-12, -1}};
  forma(g, pt, cb, 4, color(c[1]));
  forma(g, pt, cu, 4, color(c[0]));
  forma(g, pt, br, 4, color(c[2]));
  forma(g, pt, bb, 4, color(c[1]));
  forma(g, pt, bo, 4, color(c[0]));
  const Punto lu[] = {{-21, -27.4f}, {21, -27.4f}, {21, -25}, {-21, -25}};
  forma(g, pt, lu, 4, color(c[2]));
}

// Vaivén: cuánto se inclina la planta.
inline float vaiven(float t) { return 0.035f * sinf(t * 1.7f); }

// Dibujar la planta entera cuesta varias veces lo que cuesta BITO y casi no
// cambia de un cuadro al otro. Se guarda dibujada y se renueva una tira por
// cuadro. Sin memoria para la copia, se dibuja directo.
struct Copia {
  static constexpr int X0 = 158, ANCHO = 240 - X0, Y0 = 86, ALTURA = 236 - Y0, TIRA = 15;
  uint16_t *pixeles = nullptr;
  uint32_t planta = 0;
  int fila = 0;
  bool lista = false;

  void renovar(const Escena &e, uint32_t ahora, uint16_t fondo, uint16_t sombra) {
    // Mientras se retira se usa la última copia, achicada.
    if (!pixeles || (e.fase != CRECE && e.fase != ESPERA)) return;
    if (e.fase == CRECE && planta != e.desde + 1) {
      planta = e.desde + 1;
      fila = 0;
      lista = false;
    }
    uint16_t *inicio = pixeles + fila * ANCHO;
    for (int i = 0; i < TIRA * ANCHO; ++i) inicio[i] = fondo;
    Tela tira{inicio, ANCHO, TIRA, Y0 + fila};
    dibujarPlanta(tira, e.especie, e.crecimiento(ahora), 0.f, sombra, float(X0));
    fila += TIRA;
    if (fila >= ALTURA) {
      fila = 0;
      lista = true;
    }
  }

  void mostrar(Tela &g, float talla, float v, uint16_t fondo) const {
    if (talla <= 0.02f) return;
    const int paso = int(256.f / talla);
    for (int y = g.origenY < Y0 ? Y0 : g.origenY; y < g.origenY + g.alto && y < Y0 + ALTURA; ++y) {
      const int sy = MACETA_Y + (((y - MACETA_Y) * paso) >> 8) - Y0;
      if (sy < 0 || sy >= ALTURA) continue;
      const int corre = y < BORDE_Y ? int(floorf(v * float(BORDE_Y - y) + 0.5f)) : 0;
      const uint16_t *origen = pixeles + sy * ANCHO;
      uint16_t *destino = g.pixeles + (y - g.origenY) * g.ancho;
      for (int x = X0; x < g.ancho; ++x) {
        const int sx = MACETA_X + (((x - corre - MACETA_X) * paso) >> 8) - X0;
        if (sx >= 0 && sx < ANCHO && origen[sx] != fondo) destino[x] = origen[sx];
      }
    }
  }
};

inline void planta(Tela &g, const Copia &copia, const Escena &e, uint32_t ahora, uint16_t fondo,
                   uint16_t sombra) {
  const float v = vaiven(float(ahora % 3600000) / 1000.f);
  if (copia.pixeles && copia.lista) copia.mostrar(g, e.talla(ahora), v, fondo);
  else dibujarPlanta(g, e.especie, e.crecimiento(ahora), v, sombra, 0.f, e.talla(ahora));
  int x, y, radio;
  e.fruta(ahora, x, y, radio);
  if (e.fase == COMIDA) return fruto(g, e.especie, float(x), float(y), float(radio));
  // El fruto acompaña el vaivén y late apenas cuando ya se puede tocar.
  const float pulso = e.manzanaLista() ? 1.f + 0.05f * sinf(float(ahora % 3600000) * 0.004f) : 1.f;
  fruto(g, e.especie, float(x) + v * float(BORDE_Y - y), float(y), float(radio) * pulso);
}
}  // namespace Plantas
