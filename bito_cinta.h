#pragma once

#include <Adafruit_GFX.h>
#include <math.h>
#include "bito_carga.h"
#include "bito_config.h"

namespace Cinta {
struct Vista {
  int y = BITO_CINTA_OCULTA_Y;
  float mezcla = 0.f;
  bool dibujar = false;
  uint32_t desde = 0;
  uint32_t desdeColor = 0;
  EstadoCarga visto = CARGA_DESCONECTADA;
};

inline uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
  return uint16_t(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

inline uint16_t mezclar(uint16_t a, uint16_t b, float t) {
  const int ar = (a >> 11) & 31, ag = (a >> 5) & 63, ab = a & 31;
  const int br = (b >> 11) & 31, bg = (b >> 5) & 63, bb = b & 31;
  const int r = ar + int((br - ar) * t + 0.5f);
  const int g = ag + int((bg - ag) * t + 0.5f);
  const int b2 = ab + int((bb - ab) * t + 0.5f);
  return uint16_t((r << 11) | (g << 5) | b2);
}

inline uint16_t atenuar(uint16_t color, uint16_t fondo, int pct) {
  return mezclar(fondo, color, pct / 100.f);
}

inline float suave(float t) {
  if (t <= 0.f) return 0.f;
  if (t >= 1.f) return 1.f;
  return t * t * (3.f - 2.f * t);
}

inline void actualizar(Vista &v, uint32_t ahora, EstadoCarga estado, bool quiere) {
  if (quiere && (v.visto == CARGA_DESCONECTADA || v.visto == CARGA_DESCONOCIDA) &&
      (estado == CARGA_CARGANDO || estado == CARGA_LLENA)) {
    v.desde = ahora;
    v.y = BITO_CINTA_OCULTA_Y;
  }
  if (!quiere && (v.visto == CARGA_CARGANDO || v.visto == CARGA_LLENA)) v.desde = ahora;
  v.visto = quiere ? estado : CARGA_DESCONECTADA;
  if (quiere) {
    const float t = suave(float(ahora - v.desde) / float(BITO_CINTA_ENTRA_MS));
    v.y = int(BITO_CINTA_OCULTA_Y + (BITO_CINTA_Y - BITO_CINTA_OCULTA_Y) * t + 0.5f);
    v.dibujar = true;
    if (estado == CARGA_LLENA) {
      if (v.mezcla <= 0.f && v.desdeColor == 0) {
        v.desdeColor = ahora;
        if (v.y <= BITO_CINTA_OCULTA_Y + 2) v.mezcla = 1.f;
      }
      if (v.mezcla < 1.f)
        v.mezcla = suave(float(ahora - v.desdeColor) / float(BITO_CINTA_COLOR_MS));
    } else {
      v.mezcla = 0.f;
      v.desdeColor = 0;
    }
  } else if (v.dibujar) {
    const float t = suave(float(ahora - v.desde) / float(BITO_CINTA_SALE_MS));
    v.y = int(BITO_CINTA_Y + (BITO_CINTA_OCULTA_Y - BITO_CINTA_Y) * t + 0.5f);
    if (t >= 1.f) {
      v.dibujar = false;
      v.mezcla = 0.f;
    }
  }
}

inline void poligono(Adafruit_GFX &g, const int *xs, const int *ys, int n, uint16_t color) {
  int minY = ys[0], maxY = ys[0];
  for (int i = 1; i < n; ++i) {
    if (ys[i] < minY) minY = ys[i];
    if (ys[i] > maxY) maxY = ys[i];
  }
  for (int y = minY; y <= maxY; ++y) {
    int nodos[8], cuenta = 0;
    int j = n - 1;
    for (int i = 0; i < n; ++i) {
      if ((ys[i] < y && ys[j] >= y) || (ys[j] < y && ys[i] >= y)) {
        nodos[cuenta++] = xs[i] + (y - ys[i]) * (xs[j] - xs[i]) / (ys[j] - ys[i] ? ys[j] - ys[i] : 1);
        if (cuenta == 8) break;
      }
      j = i;
    }
    for (int a = 0; a < cuenta - 1; ++a)
      for (int b = a + 1; b < cuenta; ++b)
        if (nodos[b] < nodos[a]) {
          const int t = nodos[a];
          nodos[a] = nodos[b];
          nodos[b] = t;
        }
    for (int a = 0; a + 1 < cuenta; a += 2)
      if (nodos[a + 1] >= nodos[a])
        g.drawFastHLine(nodos[a], y, nodos[a + 1] - nodos[a] + 1, color);
  }
}

inline void costura(Adafruit_GFX &g, int y0, uint16_t color) {
  const int x0 = BITO_CINTA_X + 3, x1 = BITO_CINTA_X + BITO_CINTA_ANCHO - 3;
  const int y1 = y0 + BITO_CINTA_ALTO - 3;
  const int ym = y0 + 43;
  auto tramo = [&](int xa, int ya, int xb, int yb) {
    const int dx = xb - xa, dy = yb - ya;
    const int pasos = abs(dx) > abs(dy) ? abs(dx) : abs(dy);
    for (int i = 0; i <= pasos; ++i) {
      if ((i % 5) >= 3) continue;
      const int x = xa + dx * i / (pasos ? pasos : 1);
      const int y = ya + dy * i / (pasos ? pasos : 1);
      g.drawPixel(x, y, color);
    }
  };
  tramo(x0, y0 + 2, x0, y1);
  tramo(x0, y1, BITO_CINTA_X + 17, ym);
  tramo(BITO_CINTA_X + 17, ym, x1, y1);
  tramo(x1, y1, x1, y0 + 2);
}

inline void dibujar(Adafruit_GFX &g, const Vista &v, uint32_t ahora, uint16_t fondo) {
  if (!v.dibujar) return;
  const uint16_t fondoCarga = rgb565(0x61, 0x4E, 0x28);
  const uint16_t costuraCarga = rgb565(0xF5, 0xBD, 0x42);
  const uint16_t rayoCarga = rgb565(0xFF, 0xDA, 0x52);
  const uint16_t bordeCarga = rgb565(0xFF, 0xF0, 0xA0);
  const uint16_t fondoLlena = rgb565(0x22, 0x65, 0x4E);
  const uint16_t costuraLlena = rgb565(0x48, 0xD9, 0x90);
  const uint16_t rayoLlena = rgb565(0x69, 0xFF, 0x9A);
  const uint16_t bordeLlena = rgb565(0xB6, 0xFF, 0xCA);
  const uint16_t sombra = rgb565(0x06, 0x14, 0x1D);
  const float t = v.mezcla;
  const uint16_t fondoCinta = mezclar(fondoCarga, fondoLlena, t);
  const uint16_t colorCostura = mezclar(costuraCarga, costuraLlena, t);
  uint16_t colorRayo = mezclar(rayoCarga, rayoLlena, t);
  const uint16_t colorBorde = mezclar(bordeCarga, bordeLlena, t);
  if (t < 0.5f) {
    const float fase = float(ahora % BITO_CINTA_PULSO_MS) / float(BITO_CINTA_PULSO_MS);
    const float onda = 0.5f + 0.5f * sinf(fase * 6.2831853f);
    const int pct = BITO_CINTA_PULSO_MIN + int((100 - BITO_CINTA_PULSO_MIN) * onda + 0.5f);
    colorRayo = atenuar(colorRayo, fondoCinta, pct);
  }
  const int y = v.y;
  const int sx[] = {BITO_CINTA_X + 2, BITO_CINTA_X + BITO_CINTA_ANCHO + 2,
                    BITO_CINTA_X + BITO_CINTA_ANCHO + 2, BITO_CINTA_X + 17 + 2, BITO_CINTA_X + 2};
  const int sy[] = {y + 3, y + 3, y + BITO_CINTA_ALTO + 3, y + 43 + 3, y + BITO_CINTA_ALTO + 3};
  poligono(g, sx, sy, 5, sombra);
  const int xs[] = {BITO_CINTA_X, BITO_CINTA_X + BITO_CINTA_ANCHO, BITO_CINTA_X + BITO_CINTA_ANCHO,
                    BITO_CINTA_X + 17, BITO_CINTA_X};
  const int ys[] = {y, y, y + BITO_CINTA_ALTO, y + 43, y + BITO_CINTA_ALTO};
  poligono(g, xs, ys, 5, fondoCinta);
  costura(g, y, colorCostura);
  const int rx[] = {28, 16, 24, 21, 36, 28, 32};
  const int ry[] = {y + 7, y + 25, y + 25, y + 37, y + 18, y + 18, y + 7};
  poligono(g, rx, ry, 7, colorBorde);
  const int ix[] = {28, 18, 24, 22, 34, 28, 31};
  const int iy[] = {y + 9, y + 24, y + 24, y + 34, y + 19, y + 19, y + 9};
  poligono(g, ix, iy, 7, colorRayo);
  (void)fondo;
}
}  // namespace Cinta
