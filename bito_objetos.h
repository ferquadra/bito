#pragma once

#include <math.h>
#include <stdint.h>
#include "bito_juegos.h"

// Dibujo de los juguetes con bordes suavizados. El C6 no tiene FPU: los
// vértices se transforman una vez y el relleno trabaja solo con enteros.
namespace Objetos {
struct Tela {
  uint16_t *pixeles;
  int ancho, alto, origenY;
};
struct Punto { float x, y; };

inline uint16_t color(uint32_t rgb) {
  return uint16_t(((rgb >> 8) & 0xF800) | ((rgb >> 5) & 0x07E0) | ((rgb >> 3) & 0x001F));
}

// alfa de 0 a 64
inline uint16_t mezcla(uint16_t fondo, uint16_t tinta, int alfa) {
  if (alfa >= 64) return tinta;
  const int fr = fondo >> 11, fg = (fondo >> 5) & 63, fb = fondo & 31;
  const int r = fr + (((tinta >> 11) - fr) * alfa + 32) / 64;
  const int g = fg + ((((tinta >> 5) & 63) - fg) * alfa + 32) / 64;
  const int b = fb + (((tinta & 31) - fb) * alfa + 32) / 64;
  return uint16_t((r << 11) | (g << 5) | b);
}

constexpr int VERTICES = 72;

// Regla par-impar, cuatro líneas por píxel y dieciseisavos en horizontal.
inline void rellenar(Tela &g, const Punto *p, int n, uint16_t tinta, float opaco = 1.f) {
  if (n < 3 || n > VERTICES || opaco <= 0.01f) return;
  int xs[VERTICES], ys[VERTICES];
  int x0 = INT32_MAX, x1 = INT32_MIN, y0 = INT32_MAX, y1 = INT32_MIN;
  for (int i = 0; i < n; ++i) {
    xs[i] = int(floorf(p[i].x * 16.f + 0.5f));
    ys[i] = int(floorf(p[i].y * 16.f + 0.5f));
    if (xs[i] < x0) x0 = xs[i];
    if (xs[i] > x1) x1 = xs[i];
    if (ys[i] < y0) y0 = ys[i];
    if (ys[i] > y1) y1 = ys[i];
  }
  const int alfa = int(opaco * 64.f + 0.5f);
  int izq = x0 >> 4, der = x1 >> 4, arriba = y0 >> 4, abajo = y1 >> 4;
  if (izq < 0) izq = 0;
  if (der >= g.ancho) der = g.ancho - 1;
  if (arriba < g.origenY) arriba = g.origenY;
  if (abajo >= g.origenY + g.alto) abajo = g.origenY + g.alto - 1;
  if (izq > der) return;
  static uint8_t cobertura[240];
  const int limIzq = izq << 4, limDer = (der + 1) << 4;
  for (int fila = arriba; fila <= abajo; ++fila) {
    for (int x = izq; x <= der; ++x) cobertura[x] = 0;
    for (int sub = 0; sub < 4; ++sub) {
      const int y = (fila << 4) + 2 + sub * 4;
      int cruces[12], k = 0;
      for (int i = 0, j = n - 1; i < n; j = i++) {
        if ((ys[i] > y) == (ys[j] > y) || k == 12) continue;
        const int x = xs[i] + (y - ys[i]) * (xs[j] - xs[i]) / (ys[j] - ys[i]);
        int m = k++;
        while (m > 0 && cruces[m - 1] > x) { cruces[m] = cruces[m - 1]; --m; }
        cruces[m] = x;
      }
      for (int c = 0; c + 1 < k; c += 2) {
        const int a = cruces[c] < limIzq ? limIzq : cruces[c];
        const int b = cruces[c + 1] > limDer ? limDer : cruces[c + 1];
        if (b <= a) continue;
        const int pa = a >> 4, pb = b >> 4;
        if (pa == pb) {
          cobertura[pa] += b - a;
          continue;
        }
        cobertura[pa] += 16 - (a & 15);
        for (int x = pa + 1; x < pb; ++x) cobertura[x] += 16;
        if (b & 15) cobertura[pb] += b & 15;
      }
    }
    uint16_t *linea = g.pixeles + (fila - g.origenY) * g.ancho;
    for (int x = izq; x <= der; ++x)
      if (cobertura[x]) linea[x] = mezcla(linea[x], tinta, cobertura[x] * alfa / 64);
  }
}

// Seno en 64 pasos de vuelta. Evita recalcularlo en cada contorno.
inline float seno64(int i) {
  static float tabla[64];
  static bool lista = false;
  if (!lista) {
    for (int k = 0; k < 64; ++k) tabla[k] = sinf(float(k) * float(M_PI) / 32.f);
    lista = true;
  }
  return tabla[i & 63];
}
inline float coseno64(int i) { return seno64(i + 16); }

// Posición, giro y escala de un dibujo definido alrededor de (0, 0).
struct Marco {
  float x, y, c, s, sx, sy;
  Marco(float x, float y, float giro = 0.f, float sx = 1.f, float sy = 1.f)
      : x(x), y(y), c(cosf(giro)), s(sinf(giro)), sx(sx), sy(sy) {}
  Punto llevar(float px, float py) const {
    px *= sx;
    py *= sy;
    return {x + px * c - py * s, y + px * s + py * c};
  }
};

inline void forma(Tela &g, const Marco &m, const Punto *p, int n, uint16_t tinta, float opaco = 1.f) {
  Punto q[VERTICES];
  if (n > VERTICES) return;
  for (int i = 0; i < n; ++i) q[i] = m.llevar(p[i].x, p[i].y);
  rellenar(g, q, n, tinta, opaco);
}

inline void elipse(Tela &g, const Marco &m, float cx, float cy, float rx, float ry,
                   uint16_t tinta, float opaco = 1.f) {
  Punto q[32];
  for (int i = 0; i < 32; ++i) q[i] = m.llevar(cx + rx * coseno64(i * 2), cy + ry * seno64(i * 2));
  rellenar(g, q, 32, tinta, opaco);
}

// Arco grueso. Los ángulos van en 1/64 de vuelta y una vuelta entera es un aro.
inline void arco(Tela &g, float x, float y, float r, float grosor, int desde, int pasos,
                 uint16_t tinta, float opaco = 1.f) {
  Punto q[VERTICES];
  const int salto = pasos > 32 ? 2 : 1, n = pasos / salto + 1;
  if (n * 2 > VERTICES) return;
  for (int i = 0; i < n; ++i) {
    const float c = coseno64(desde + i * salto), s = seno64(desde + i * salto);
    q[i] = {x + (r + grosor / 2) * c, y + (r + grosor / 2) * s};
    q[2 * n - 1 - i] = {x + (r - grosor / 2) * c, y + (r - grosor / 2) * s};
  }
  rellenar(g, q, n * 2, tinta, opaco);
}

inline void linea(Tela &g, Punto a, Punto b, float grosor, uint16_t tinta, float opaco = 1.f) {
  const float dx = b.x - a.x, dy = b.y - a.y, largo = sqrtf(dx * dx + dy * dy) + 0.001f;
  const float nx = -dy / largo * grosor / 2, ny = dx / largo * grosor / 2;
  const Punto q[] = {{a.x + nx, a.y + ny}, {b.x + nx, b.y + ny}, {b.x - nx, b.y - ny}, {a.x - nx, a.y - ny}};
  rellenar(g, q, 4, tinta, opaco);
}

inline void curva(Punto *salida, int &n, Punto a, Punto c, Punto b, int pasos) {
  for (int i = 0; i < pasos; ++i) {
    const float t = float(i) / float(pasos), u = 1.f - t;
    salida[n++] = {u * u * a.x + 2 * u * t * c.x + t * t * b.x, u * u * a.y + 2 * u * t * c.y + t * t * b.y};
  }
}

inline void mariposa(Tela &g, const Juegos::Objeto &o, float opaco) {
  static Punto ala[16], cola[16];
  static int na = 0, nc = 0;
  if (!na) {
    curva(ala, na, {0, 1}, {-9, -17}, {-17, -18}, 4);
    curva(ala, na, {-17, -18}, {-27, -19}, {-24, -7}, 5);
    curva(ala, na, {-24, -7}, {-21, 3}, {0, 3}, 5);
    curva(cola, nc, {0, 1}, {-22, 1}, {-19, 9}, 5);
    curva(cola, nc, {-19, 9}, {-16, 18}, {-9, 15}, 5);
    curva(cola, nc, {-9, 15}, {-3, 12}, {0, 3}, 4);
  }
  const uint16_t borde = color(0x793C46), naranja = color(0xFF9E62), coral = color(0xF86C77);
  const uint16_t crema = color(0xFFE590), cuerpo = color(0x5E2A3C), antena = color(0xFEE5B2);
  for (int lado = -1; lado <= 1; lado += 2) {
    const Marco m(o.x, o.y, o.giro, float(lado) * -o.sx, 1.f);
    const Marco b(o.x, o.y, o.giro, float(lado) * -(o.sx * 1.07f + 0.03f), 1.08f);
    forma(g, b, cola, nc, borde, opaco);
    forma(g, b, ala, na, borde, opaco);
    forma(g, m, cola, nc, coral, opaco);
    forma(g, m, ala, na, naranja, opaco);
    elipse(g, m, -16.f, -10.f, 4.8f, 4.6f, crema, opaco);
    elipse(g, m, -12.f, 9.f, 3.2f, 2.8f, crema, opaco);
  }
  const Marco m(o.x, o.y, o.giro);
  for (int lado = -1; lado <= 1; lado += 2) {
    linea(g, m.llevar(0, -8), m.llevar(lado * 3.f, -14), 1.4f, antena, opaco);
    linea(g, m.llevar(lado * 3.f, -14), m.llevar(lado * 6.5f, -16), 1.4f, antena, opaco);
    elipse(g, m, lado * 6.8f, -16.f, 1.4f, 1.4f, antena, opaco);
  }
  elipse(g, m, 0, 2, 2.5f, 9.5f, cuerpo, opaco);
  elipse(g, m, 0, -7, 2.9f, 2.9f, cuerpo, opaco);
}

inline void pelota(Tela &g, const Juegos::Objeto &o, float altura, uint16_t sombra, float opaco) {
  const Marco piso(o.x, float(BITO_SOMBRA_Y) + 2.f);
  elipse(g, piso, 0, 0, fmaxf(8.f, 19.f - altura * 0.1f), 3.4f, sombra, opaco);
  // El aplastamiento es vertical en pantalla. El dibujo gira adentro.
  const float r = o.r, c = cosf(o.giro), s = sinf(o.giro);
  auto girar = [&](float x, float y) {
    return Punto{o.x + (x * c - y * s) * o.sx, o.y + (x * s + y * c) * o.sy};
  };
  const Marco m(o.x, o.y, 0.f, o.sx, o.sy);
  elipse(g, m, 0, 0, r + 1.2f, r + 1.2f, color(0xA83E43), opaco);
  elipse(g, m, 0, 0, r, r, color(0xFF7966), opaco);
  Punto q[VERTICES];
  int n = 0;
  // Franja crema del ecuador: dos arcos del borde unidos por curvas.
  for (int i = 0; i <= 5; ++i) q[n++] = girar(r * coseno64(-3 + i), r * seno64(-3 + i));
  for (int i = 1; i < 8; ++i) {
    const float x = r * (1.f - 2.f * float(i) / 8.f);
    q[n++] = girar(x, 3.5f - 7.f * (1.f - x * x / (r * r)) + 1.f);
  }
  for (int i = 0; i <= 5; ++i) q[n++] = girar(r * coseno64(30 + i), r * seno64(30 + i));
  for (int i = 1; i < 8; ++i) {
    const float x = r * (-1.f + 2.f * float(i) / 8.f);
    q[n++] = girar(x, -5.f - 7.f * (1.f - x * x / (r * r)));
  }
  rellenar(g, q, n, color(0xFFF6DC), opaco);
  // Casquete amarillo.
  n = 0;
  for (int i = 0; i <= 20; ++i) q[n++] = girar(r * coseno64(6 + i), r * seno64(6 + i));
  for (int i = 1; i < 8; ++i) {
    const float x = r * 0.83f * (-1.f + 2.f * float(i) / 8.f);
    q[n++] = girar(x, 10.f - 6.f * (1.f - x * x / (r * r)));
  }
  rellenar(g, q, n, color(0xFFCA54), opaco);
  // Luz y sombra fijas: no giran con la pelota.
  elipse(g, Marco(o.x - 6.5f, o.y - 9.f * o.sy, -0.6f), 0, 0, 4.6f, 2.5f, 0xFFFF, 0.85f * opaco);
}

inline void burbuja(Tela &g, const Juegos::Objeto &o, float opaco) {
  if (o.rompe > 0.f) {
    const float r = o.r * (1.f + 0.75f * o.rompe), gota = (1.f - o.rompe) * (1.2f + o.r * 0.07f);
    if (gota < 0.3f) return;
    for (int i = 0; i < 8; ++i)
      elipse(g, Marco(o.x + r * coseno64(i * 8 + 3), o.y + r * seno64(i * 8 + 3) + 5.f * o.rompe * o.rompe),
             0, 0, gota, gota, color(0xACF1FF), opaco);
    return;
  }
  const float r = o.r;
  elipse(g, Marco(o.x, o.y), 0, 0, r, r, color(0x60DAFF), 0.17f * opaco);
  arco(g, o.x, o.y, r, r > 12.f ? 1.7f : 1.4f, 0, 64, color(0x90E6FF), opaco);
  if (r < 4.f) return;
  arco(g, o.x, o.y, r * 0.74f, r * 0.15f + 0.5f, 34, 11, 0xFFFF, opaco);
  arco(g, o.x, o.y, r * 0.76f, r * 0.1f + 0.5f, 3, 11, color(0xFFB6CF), opaco);
  elipse(g, Marco(o.x + r * 0.24f, o.y - r * 0.7f), 0, 0, r * 0.09f + 0.4f, r * 0.09f + 0.4f, 0xFFFF, opaco);
}

inline void avion(Tela &g, const Juegos::Pose &p) {
  for (int i = 0; i < p.estela; ++i)
    elipse(g, Marco(p.estelaX[i], p.estelaY[i]), 0, 0, 1.5f, 1.5f, color(0x80B6BD),
           p.opaco * (1.f - float(i) / float(Juegos::ESTELA)) * 0.9f);
  static const Punto contorno[] = {{23, 0}, {-19, -16}, {-13, 0}, {-19, 16}};
  static const Punto ala[] = {{21, -0.4f}, {-17, -14}, {-12, -0.4f}};
  static const Punto otra[] = {{21, 0.4f}, {-12, 0.4f}, {-17, 14}};
  static const Punto quilla[] = {{20, 0.4f}, {-12, 0.4f}, {-9, 8.5f}};
  const Marco m(p.o[0].x, p.o[0].y, p.o[0].giro);
  forma(g, m, contorno, 4, color(0x35617A), p.opaco);
  forma(g, m, ala, 3, color(0xFFF8DF), p.opaco);
  forma(g, m, otra, 3, color(0x9EDBEB), p.opaco);
  forma(g, m, quilla, 3, color(0x5C9BBA), p.opaco);
}

inline void dibujar(Tela g, Juegos::Tipo tipo, const Juegos::Pose &p, uint16_t sombra) {
  if (!p.activo) return;
  if (tipo == Juegos::BURBUJAS) {
    for (int i = 0; i < Juegos::BURBUJAS_MAX; ++i)
      if (p.o[i].visible) burbuja(g, p.o[i], p.opaco);
    return;
  }
  if (!p.o[0].visible) return;
  if (tipo == Juegos::MARIPOSA) mariposa(g, p.o[0], p.opaco);
  else if (tipo == Juegos::PELOTA) pelota(g, p.o[0], p.altura, sombra, p.opaco);
  else if (tipo == Juegos::AVION) avion(g, p);
}
}  // namespace Objetos
