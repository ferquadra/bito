#pragma once

#include "bito_reloj.h"

// La hora local elige la escena. Solo el tiempo monotónico mueve la pose.
struct Descanso {
  enum Etapa { SIN_HORA, DIA, CALMA, SOMNOLENCIA, NOCHE };
  Etapa etapa = SIN_HORA;
  uint32_t desde = 0;
  bool despertando = false;
  bool vigilia = false, oscuro = false;
  uint32_t actividad = 0;
  static constexpr uint32_t VIGILIA_MS = 30000;
  static constexpr uint32_t REGRESO_MS = 5000;
  static constexpr uint32_t LUZ_NOCTURNA_MS = 45000;
  static constexpr uint32_t DESPERTAR_MS = 3200;

  static Etapa clasificar(int segundos) {
    if (segundos < 0) return SIN_HORA;
    const int minuto = segundos / 60;
    if (esNoche(minuto)) return NOCHE;
    if (minuto >= 21 * 60 + 30) return SOMNOLENCIA;
    return minuto >= 20 * 60 ? CALMA : DIA;
  }

  bool actualizar(int segundos, uint32_t ahora, bool ajuste) {
    const Etapa nueva = clasificar(segundos);
    if (despertando && ahora - desde >= DESPERTAR_MS) despertando = false;
    if (!ajuste && nueva == etapa) {
      if (!vigilia || ahora - actividad < VIGILIA_MS) return false;
      vigilia = false;
      oscuro = true;
      desde = ahora;
      return true;
    }
    despertando = !ajuste && dormido() && nueva == DIA;
    vigilia = oscuro = false;
    etapa = nueva;
    desde = ahora;
    return true;
  }

  bool dormido() const { return etapa == NOCHE && !vigilia; }
  uint32_t regresoMs(uint32_t ahora) const {
    const uint32_t dt = ahora - actividad;
    const uint32_t inicio = VIGILIA_MS - REGRESO_MS;
    return vigilia && dt > inicio ? dt - inicio : 0;
  }

  void interactuar(uint32_t ahora) {
    if (vigilia) actividad = ahora;
  }
  bool conLuz(uint32_t ahora) const {
    return !dormido() || (!oscuro && ahora - desde < LUZ_NOCTURNA_MS);
  }

  bool agitar(uint32_t ahora) {
    if (!dormido() || conLuz(ahora)) return false;
    vigilia = despertando = true;
    desde = actividad = ahora;
    return true;
  }

  static uint64_t esperaUs(int segundos, int fraccionMs) {
    if (clasificar(segundos) != NOCHE) return 0;
    const int restantes = (8 * 3600 + 86400 - segundos) % 86400;
    return uint64_t(restantes * 1000 - fraccionMs) * 1000;
  }
};
