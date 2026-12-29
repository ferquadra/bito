#pragma once

#include <stdint.h>
#include "bito_config.h"

// Una vez por día, en algún momento del mediodía, BITO va al baño y vuelve.
// No toca felicidad, apetito ni recuerdos.
namespace Bano {
enum Fase : uint8_t { NADA, APURO, SALE, AUSENTE, VUELVE, LAVADO };

constexpr int DESDE_S = 11 * 3600 + 30 * 60, HASTA_S = 13 * 3600 + 30 * 60;
constexpr uint32_t APURO_MS = 5000, CAMINA_MS = 4000, LAVADO_MS = 8000;
constexpr uint32_t AUSENTE_MS = BITO_FAST_TEST ? 20000 : 7UL * 60000;
constexpr int FUERA_X = -230;

inline float suave(float t) { return t <= 0.f ? 0.f : t >= 1.f ? 1.f : t * t * (3.f - 2.f * t); }

struct Estado {
  Fase fase = NADA;
  uint32_t desde = 0;
  int momento = -1;     // segundo del día elegido
  bool hecho = false;
  uint8_t respuestas = 0;

  bool activo() const { return fase != NADA; }
  bool ausente() const { return fase == AUSENTE; }
  // Mientras se lava ya se lo puede acariciar.
  bool atiende() const { return fase == NADA || fase == LAVADO; }

  void pasar(Fase f, uint32_t ahora) {
    fase = f;
    desde = ahora;
  }
  void empezar(uint32_t ahora) {
    hecho = true;
    respuestas = 0;
    pasar(APURO, ahora);
  }
  void cancelar() { fase = NADA; }

  // Devuelve true al cambiar de fase.
  bool actualizar(uint32_t ahora, int segundos, bool libre, uint32_t (*azar)(uint32_t, uint32_t)) {
    const uint32_t dt = ahora - desde;
    switch (fase) {
      case NADA:
        if (segundos < 0) return false;
        if (segundos < DESDE_S) {
          hecho = false;
          momento = -1;
          return false;
        }
        if (hecho || segundos > HASTA_S) return false;
        if (momento < 0) momento = int(azar(uint32_t(segundos), uint32_t(HASTA_S)));
        if (segundos < momento || !libre) return false;
        empezar(ahora);
        return true;
      case APURO:
        if (dt < APURO_MS) return false;
        pasar(SALE, ahora);
        return true;
      case SALE:
        if (dt < CAMINA_MS) return false;
        pasar(AUSENTE, ahora);
        return true;
      case AUSENTE:
        if (dt < AUSENTE_MS) return false;
        pasar(VUELVE, ahora);
        return true;
      case VUELVE:
        if (dt < CAMINA_MS) return false;
        pasar(LAVADO, ahora);
        return true;
      case LAVADO:
        if (dt < LAVADO_MS) return false;
        pasar(NADA, ahora);
        return true;
    }
    return false;
  }

  // Corrimiento horizontal de BITO en pantalla.
  int lugar(uint32_t ahora) const {
    const float t = float(ahora - desde) / float(CAMINA_MS);
    if (fase == SALE) return int(float(FUERA_X) * (t < 1.f ? t * (0.4f + 0.6f * t) : 1.f));
    if (fase == AUSENTE) return FUERA_X;
    if (fase == VUELVE) return int(float(FUERA_X) * (1.f - suave(t)));
    return 0;
  }

  // 0 a 1: cuánto asoma el cartelito que deja en su lugar.
  float cartel(uint32_t ahora) const {
    const uint32_t dt = ahora - desde;
    if (fase == SALE) return suave((float(dt) - 2800.f) / 900.f);
    if (fase == AUSENTE) return 1.f;
    if (fase == VUELVE) return 1.f - suave(float(dt) / 700.f);
    return 0.f;
  }
};
}  // namespace Bano
