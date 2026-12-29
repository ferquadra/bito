#pragma once

#include <stdint.h>
#include "bito_config.h"

// Política de compañía. El tiempo es vigilia acumulada, no la hora editable.
namespace Compania {
enum Modo : uint8_t { SOCIAL, INDEPENDIENTE, TRANQUILO };

struct Plazos {
  uint32_t cantoMin, cantoMax, cartelMin, cartelMax;
  bool pedido, cancion, juego, trinoPaseo;
};

inline uint64_t despiertoSinContacto(uint64_t actividad, uint64_t marca) {
  return actividad > marca ? actividad - marca : 0;
}

inline Modo modoDe(uint64_t sinContacto, bool huboContacto) {
  if (!huboContacto) {
    return sinContacto >= BITO_MODO_TRANQUILO_MS ? TRANQUILO : INDEPENDIENTE;
  }
  if (sinContacto < BITO_MODO_SOCIAL_MS) return SOCIAL;
  if (sinContacto < BITO_MODO_TRANQUILO_MS) return INDEPENDIENTE;
  return TRANQUILO;
}

inline Plazos plazosDe(Modo modo) {
  if (modo == SOCIAL)
    return {BITO_CANTO_SOCIAL_MIN_MS, BITO_CANTO_SOCIAL_MAX_MS,
            BITO_MENSAJE_SOCIAL_MIN_MS, BITO_MENSAJE_SOCIAL_MAX_MS,
            true, true, false, true};
  if (modo == INDEPENDIENTE)
    return {BITO_CANTO_INDEP_MIN_MS, BITO_CANTO_INDEP_MAX_MS,
            BITO_MENSAJE_INDEP_MIN_MS, BITO_MENSAJE_INDEP_MAX_MS,
            false, false, true, false};
  return {BITO_CANTO_TRANQ_MIN_MS, BITO_CANTO_TRANQ_MAX_MS,
          BITO_MENSAJE_TRANQ_MIN_MS, BITO_MENSAJE_TRANQ_MAX_MS,
          false, false, true, false};
}

inline void juegoEspera(Modo modo, uint32_t &minimo, uint32_t &maximo) {
  if (modo == TRANQUILO) {
    minimo = BITO_JUEGO_TRANQ_MIN_MS;
    maximo = BITO_JUEGO_TRANQ_MAX_MS;
  } else {
    minimo = BITO_JUEGO_INDEP_MIN_MS;
    maximo = BITO_JUEGO_INDEP_MAX_MS;
  }
}

// Al pasar a un modo más activo, acortar un plazo largo una sola vez y dejar
// al menos el silencio mínimo. Al pasar a uno más quieto, respetar lo ya
// cumplido; si ya venció, sumar una espera para no avisar en el cruce.
inline uint32_t ajustarPlazo(uint32_t ahora, uint32_t ultimo, uint32_t plazo,
                            uint32_t nuevoMin, uint32_t nuevoMax, bool masActivo,
                            uint32_t (*azar)(uint32_t, uint32_t)) {
  const uint32_t transcurrido = ahora - ultimo;
  if (masActivo) {
    if (plazo > nuevoMax) plazo = nuevoMax;
    if (transcurrido + BITO_CANAL_MINIMO_MS > plazo)
      plazo = transcurrido + BITO_CANAL_MINIMO_MS;
    return plazo;
  }
  if (transcurrido >= plazo) {
    const uint32_t extra = azar ? azar(nuevoMin, nuevoMax) : nuevoMin;
    return transcurrido + extra;
  }
  if (plazo < nuevoMin) return nuevoMin;
  return plazo;
}

struct Estado {
  uint64_t marcaContacto = 0;
  uint64_t marcaVigilia = 0;
  bool huboContacto = false;
  bool enVigilia = false;
  Modo modo = INDEPENDIENTE;
  uint32_t ultimoCanto = 0, esperaCanto = 0;
  uint32_t ultimoCartel = 0, esperaCartel = 0;
  uint32_t ultimoPedido = 0;
  bool pedidoBloqueado = true;

  uint64_t sinContacto(uint64_t actividad) const {
    return despiertoSinContacto(actividad, huboContacto ? marcaContacto : marcaVigilia);
  }

  void entrarVigilia(uint64_t actividad, uint32_t ahora, uint32_t (*azar)(uint32_t, uint32_t)) {
    enVigilia = true;
    marcaVigilia = actividad;
    if (!huboContacto) marcaContacto = actividad;
    modo = modoDe(sinContacto(actividad), huboContacto);
    const Plazos p = plazosDe(modo);
    ultimoCanto = ultimoCartel = ahora;
    esperaCanto = azar ? azar(p.cantoMin, p.cantoMax) : p.cantoMin;
    esperaCartel = azar ? azar(p.cartelMin, p.cartelMax) : p.cartelMin;
    if (!ultimoPedido) {
      ultimoPedido = ahora;
      pedidoBloqueado = true;
    }
  }

  void salirVigilia() { enVigilia = false; }

  void contacto(uint64_t actividad, uint32_t ahora, uint32_t (*azar)(uint32_t, uint32_t)) {
    const Modo previo = modo;
    huboContacto = true;
    marcaContacto = actividad;
    modo = SOCIAL;
    if (previo != SOCIAL) {
      const Plazos p = plazosDe(SOCIAL);
      esperaCanto = ajustarPlazo(ahora, ultimoCanto, esperaCanto, p.cantoMin, p.cantoMax,
                                 true, azar);
      esperaCartel = ajustarPlazo(ahora, ultimoCartel, esperaCartel, p.cartelMin, p.cartelMax,
                                  true, azar);
    }
  }

  Modo actualizar(uint64_t actividad, uint32_t ahora, uint32_t (*azar)(uint32_t, uint32_t)) {
    if (!enVigilia) return modo;
    const Modo nuevo = modoDe(sinContacto(actividad), huboContacto);
    if (nuevo == modo) return modo;
    const bool masActivo = nuevo < modo;
    const Plazos p = plazosDe(nuevo);
    esperaCanto = ajustarPlazo(ahora, ultimoCanto, esperaCanto, p.cantoMin, p.cantoMax,
                               masActivo, azar);
    esperaCartel = ajustarPlazo(ahora, ultimoCartel, esperaCartel, p.cartelMin, p.cartelMax,
                                masActivo, azar);
    modo = nuevo;
    return modo;
  }

  bool puedePedido(uint32_t ahora) const {
    if (!plazosDe(modo).pedido) return false;
    return ahora - ultimoPedido >= BITO_AFECTO_MS;
  }

  void anotarPedido(uint32_t ahora) {
    ultimoPedido = ahora;
    pedidoBloqueado = true;
  }

  void anotarCanto(uint32_t ahora, uint32_t (*azar)(uint32_t, uint32_t)) {
    const Plazos p = plazosDe(modo);
    ultimoCanto = ahora;
    esperaCanto = azar ? azar(p.cantoMin, p.cantoMax) : p.cantoMin;
  }

  void anotarCartel(uint32_t ahora, uint32_t (*azar)(uint32_t, uint32_t)) {
    const Plazos p = plazosDe(modo);
    ultimoCartel = ahora;
    esperaCartel = azar ? azar(p.cartelMin, p.cartelMax) : p.cartelMin;
  }

  bool venceCanto(uint32_t ahora) const { return ahora - ultimoCanto >= esperaCanto; }
  bool venceCartel(uint32_t ahora) const { return ahora - ultimoCartel >= esperaCartel; }
};
}  // namespace Compania
