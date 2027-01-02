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
  // Velada: despierto de noche porque alguien abrió el menú. Hace lo que le
  // piden, pero nada por su cuenta. "ocupado" lo avisa el sketch.
  bool velada = false, ocupado = false;
  // Pedida desde el menú: apaga la luz apenas se duerme.
  bool pronto = false;
  uint32_t ultimoContacto = 0, cabeceoDesde = 0;
  static constexpr uint32_t CABECEO_MS = 7000;
  static constexpr uint32_t VIGILIA_MS = 30000;
  static constexpr uint32_t REGRESO_MS = 5000;
  static constexpr uint32_t LUZ_NOCTURNA_MS = 45000;
  static constexpr uint32_t LUZ_PRONTO_MS = 2000;
  // Recién mandado a dormir puede seguir en la mano: no lo despierta el movimiento.
  static constexpr uint32_t GRACIA_MS = 30000;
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
    // A las 22 no corta lo que se pidió desde el menú.
    if (!ajuste && nueva == NOCHE && !siesta && ocupado) {
      velada = true;
      etapa = nueva;
      return false;
    }
    despertando = !ajuste && dormido() && nueva == DIA;
    if (ajuste || etapa == NOCHE || etapa == SIN_HORA) ultimoContacto = ahora;
    // Si la noche lo encuentra en plena siesta, sigue a oscuras.
    oscuro = siesta && nueva == NOCHE;
    vigilia = siesta = cabeceando = velada = pronto = false;
    etapa = nueva;
    desde = ahora;
    return true;
  }

  bool dormido() const { return siesta || (etapa == NOCHE && !vigilia && !velada); }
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
    cabeceando = pronto = false;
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
    if (velada) velada = false;
    else siesta = true;
    desde = ahora;
    return true;
  }
  // Devuelve true si estaba dormido.
  bool velar(uint32_t ahora) {
    if (etapa != NOCHE || velada) return false;
    const bool dormia = dormido();
    velada = true;
    vigilia = oscuro = false;
    if (dormia) {
      despertando = true;
      desde = ahora;
    }
    contacto(ahora);
    return dormia;
  }
  bool terminaVelada(uint32_t ahora) const {
    return velada && !ocupado && !cabeceando && !despertando && ahora - ultimoContacto >= BITO_VELADA_MS;
  }

  bool despertarSiesta(uint32_t ahora) {
    if (!siesta) return false;
    siesta = oscuro = false;
    despertando = true;
    desde = ahora;
    contacto(ahora);
    return true;
  }

  // Lo que falta para que el movimiento pueda despertarlo. Un toque, siempre.
  uint32_t graciaMs(uint32_t ahora) const {
    const uint32_t dt = ahora - desde;
    return siesta && pronto && dt < GRACIA_MS ? GRACIA_MS - dt : 0;
  }

  void interactuar(uint32_t ahora) {
    if (vigilia) actividad = ahora;
  }
  bool conLuz(uint32_t ahora) const {
    return !dormido() || (!oscuro && ahora - desde < (pronto ? LUZ_PRONTO_MS : LUZ_NOCTURNA_MS));
  }

  bool agitar(uint32_t ahora) {
    if (!dormido() || conLuz(ahora)) return false;
    vigilia = despertando = true;
    pronto = false;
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
