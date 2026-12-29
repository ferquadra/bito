#pragma once
#include <Adafruit_GFX.h>
#include "bito_incubacion.h"

namespace Cascaron {
// Geometría por filas, también para el lienzo de 40 px. Las manchas y el
// borde de la grieta viajan con cada mitad, sin otro buffer de pantalla.
inline void dibujar(Adafruit_GFX &g, uint32_t edad, uint32_t mimo, bool dormido,
                    uint16_t piel, uint16_t claro, uint16_t borde, uint16_t sombra,
                    uint32_t nacer = Vida::NACER_MS) {
  const auto fase = Vida::fase(edad, nacer);
  const bool abierto = fase == Vida::NACIDO;
  const uint32_t nacimiento = edad >= Vida::NACER_MS ? Vida::NACER_MS : nacer;
  const uint32_t dt = abierto ? edad - nacimiento : 0;
  if (dt >= 1050) return;
  const float salida = dt / 1050.f;
  const int caida = int(160 * salida * salida);
  const uint32_t preludio = Vida::preludioDe(nacer);
  const float final = fase == Vida::PRELUDIO ? (edad - preludio) / float(nacer - preludio) : 0.f;
  const float progreso = abierto ? 1.f : float(edad) / float(nacer);
  const float gesto = mimo < 1100 ? sinf(mimo * 0.00571f) * (1.f - mimo / 1100.f) : 0.f;
  float balanceo = (3 + 6 * progreso) * sinf(edad * .0022f);
  if (fase == Vida::GOLPES && edad % 18000 < 520) balanceo += 4 * sinf(edad * .048f);
  if (final > .5f) balanceo += 7 * sinf(edad * .067f);
  if (abierto) balanceo = 0;
  else if (dormido) balanceo = sinf(edad * .0016f);
  else balanceo += 14 * gesto;
  const int grieta = abierto || fase == Vida::PRELUDIO ? 148 : int(progreso * 148.f);
  const int hueco = abierto ? 43 + int(84 * salida) : final > .80f ? int((final - .80f) * 50) : 0;
  if (!abierto) g.fillEllipse(120, BITO_SOMBRA_Y, 59, 8, sombra);
  for (int fila = 0; fila <= 148; ++fila) {
    const float t = (fila - 74) / 74.f;
    const int radio = int(55 * sqrtf(1 - t * t) * (1 + .19f * t));
    const int centro = 120 + int(balanceo * (1 - t) * .5f);
    const int y = 78 + fila + caida;
    const int zigzag = (abs(fila % 32 - 16) - 8) * 3 / 4;
    const int corte = fila < grieta ? constrain(zigzag, -radio, radio) : 0;
    for (int lado = -1; lado <= 1; lado += 2) {
      const int x = centro + lado * hueco;
      const int a = lado < 0 ? -radio : corte + 1;
      const int b = lado < 0 ? corte : radio;
      if (b < a) continue;
      g.drawFastHLine(x + a, y, b - a + 1, borde);
      if (fila < 3 || fila > 145) continue;
      const int margen = fila < grieta ? 1 : 0;
      const int izq = lado < 0 ? a + 3 : a + margen;
      const int der = lado < 0 ? b - margen : b - 3;
      if (der < izq) continue;
      g.drawFastHLine(x + izq, y, der - izq + 1, claro);
      const int manchas[][3] = {{-22, 65, 13}, {23, 103, 16}, {19, 40, 7}, {-28, 116, 6}};
      for (const auto &m : manchas) {
        const int dy = fila - m[1];
        if (abs(dy) > m[2]) continue;
        const int ancho = int(sqrtf(m[2] * m[2] - dy * dy));
        const int inicio = max(izq, m[0] - ancho), fin = min(der, m[0] + ancho);
        if (fin >= inicio) g.drawFastHLine(x + inicio, y, fin - inicio + 1, piel);
      }
    }
  }
}
}  // namespace Cascaron
