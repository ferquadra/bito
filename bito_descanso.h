#pragma once

#include "bito_config.h"
#include "bito_reloj.h"

// La hora local elige la escena. Solo el tiempo monotónico mueve la pose.
struct Descanso {
  enum Etapa { SIN_HORA, DIA, CALMA, SOMNOLENCIA, NOCHE };
  Etapa etapa = SIN_HORA;
  uint32_t desde = 0;
  bool despertando = false;
  bool vigilia = false, oscuro = false;
  uint32_t actividad = 0;
  // Siesta diurna: BITO_SIESTA_MS sin contacto ni movimiento.
  bool siesta = false, cabeceando = false;
  uint32_t ultimoContacto = 0, cabeceoDesde = 0;
  static constexpr uint32_t CABECEO_MS = 7000;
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
    if (siesta && !ajuste && nueva != NOCHE && nueva != SIN_HORA) {
      etapa = nueva;
      return false;
    }
    if (despertando && ahora - desde >= DESPERTAR_MS) despertando = false;
    if (!ajuste && nueva == etapa) {
      if (!vigilia || ahora - actividad < VIGILIA_MS) return false;
      vigilia = false;
      oscuro = true;
      desde = ahora;
      return true;
    }
    despertando = !ajuste && dormido() && nueva == DIA;
    if (ajuste || etapa == NOCHE || etapa == SIN_HORA) ultimoContacto = ahora;
    // Si la noche lo encuentra en plena siesta, sigue a oscuras.
    oscuro = siesta && nueva == NOCHE;
    vigilia = siesta = cabeceando = false;
    etapa = nueva;
    desde = ahora;
    return true;
  }

  bool dormido() const { return siesta || (etapa == NOCHE && !vigilia); }
  uint32_t regresoMs(uint32_t ahora) const {
    if (cabeceando) {
      const uint32_t t = ahora - cabeceoDesde, espera = CABECEO_MS - REGRESO_MS;
      return t > espera ? t - espera : 0;
    }
    const uint32_t dt = ahora - actividad;
    const uint32_t inicio = VIGILIA_MS - REGRESO_MS;
    return vigilia && dt > inicio ? dt - inicio : 0;
  }

  // Cada contacto o movimiento da otras cuatro horas.
  void contacto(uint32_t ahora) {
    ultimoContacto = ahora;
    cabeceando = false;
  }
  bool tocaSiesta(uint32_t ahora) const {
    return etapa != SIN_HORA && etapa != NOCHE && !siesta && !cabeceando && !despertando &&
           ahora - ultimoContacto >= BITO_SIESTA_MS;
  }
  void empezarCabeceo(uint32_t ahora) {
    cabeceando = true;
    cabeceoDesde = ahora;
  }
  // Devuelve true en el momento en que se queda dormido.
  bool dormirse(uint32_t ahora) {
    if (!cabeceando || ahora - cabeceoDesde < CABECEO_MS) return false;
    cabeceando = oscuro = false;
    siesta = true;
    desde = ahora;
    return true;
  }
  bool despertarSiesta(uint32_t ahora) {
    if (!siesta) return false;
    siesta = oscuro = false;
    despertando = true;
    desde = ahora;
    contacto(ahora);
    return true;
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

  // Durante la siesta, dormir como mucho hasta que empiece la noche.
  static uint64_t esperaSiestaUs(int segundos, int fraccionMs) {
    if (segundos < 0 || clasificar(segundos) == NOCHE) return 0;
    return uint64_t((22 * 3600 - segundos) * 1000 - fraccionMs) * 1000;
  }

  static uint64_t esperaUs(int segundos, int fraccionMs) {
    if (clasificar(segundos) != NOCHE) return 0;
    const int restantes = (8 * 3600 + 86400 - segundos) % 86400;
    return uint64_t(restantes * 1000 - fraccionMs) * 1000;
  }
};
