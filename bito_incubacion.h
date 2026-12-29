#pragma once
#include "bito_config.h"

namespace Vida {
// El valor 2 pertenece a las fichas juveniles de 1.3.0.
enum Etapa : uint8_t { HUEVO, NINEZ, JUVENTUD, VEJEZ, VISTA_JUVENIL = JUVENTUD };
constexpr uint32_t NACER_MS = BITO_FAST_TEST ? 180000 : 10800000;
constexpr uint32_t NACER_TOQUE_MS = BITO_FAST_TEST ? 30000 : 600000;
constexpr uint32_t TOQUES_NACER = 10;
constexpr uint64_t DIA_MS = 86400000ULL;
constexpr uint64_t NINEZ_MS = BITO_FAST_TEST ? 7 * 60000ULL : 7 * DIA_MS;
constexpr uint64_t JUVENTUD_MS = BITO_FAST_TEST ? 10 * 60000ULL : 365 * DIA_MS;
constexpr uint64_t CRECER_MS = NACER_MS + NINEZ_MS;
constexpr uint64_t ENVEJECER_MS = CRECER_MS + JUVENTUD_MS;
constexpr uint32_t PRELUDIO_MS = NACER_MS - 10000;
constexpr uint32_t PRESENTACION_MS = 4200;

inline uint32_t plazoNacer(uint32_t toques) {
  return toques >= TOQUES_NACER ? NACER_TOQUE_MS : NACER_MS;
}
inline uint32_t preludioDe(uint32_t nacer) {
  return nacer > 10000 ? nacer - 10000 : nacer * 9 / 10;
}

enum Fase { INTACTO, GOLPES, GRIETAS, PRELUDIO, NACIDO };
inline Fase fase(uint64_t edad, uint32_t nacer = NACER_MS) {
  if (edad >= nacer) return NACIDO;
  if (edad >= preludioDe(nacer)) return PRELUDIO;
  if (edad >= nacer * 2 / 3) return GRIETAS;
  return edad >= nacer / 3 ? GOLPES : INTACTO;
}

// Los efectos solo se disparan al cruzar su instante en una escena visible.
// No encolar sonidos ni una segunda salida del cascarón al recuperar una ficha.
struct Secuencia {
  enum Sonido { NADA, TOC, LLAMADA, MOTIVO };
  uint64_t previa = 0;
  bool visibleAntes = false, presentando = false;

  Sonido actualizar(uint64_t edad, bool nacio, bool visible, bool audio, uint32_t nacer = NACER_MS) {
    const uint64_t desde = previa;
    const bool continuo = visibleAntes && visible && edad >= desde && edad - desde < 500;
    previa = edad;
    visibleAntes = visible;
    const uint32_t escena = nacio || edad >= NACER_MS ? NACER_MS : nacer;
    if (!visible || edad >= escena + PRESENTACION_MS) presentando = false;
    else if (nacio) presentando = visible;
    if (!visible || !audio) return NADA;
    if (presentando && desde < escena + 2100 && edad >= escena + 2100) return MOTIVO;
    if (edad >= escena) return NADA;
    if (!continuo && !nacio) return NADA;
    const uint32_t preludio = preludioDe(nacer);
    if (desde < preludio && edad >= preludio) return LLAMADA;
    if (fase(edad, nacer) == GOLPES && desde / 18000 != edad / 18000) return TOC;
    return NADA;
  }
};
}  // namespace Vida
