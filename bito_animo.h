#pragma once

#include "bito_config.h"
#include "bito_tipos.h"

// No modifica la felicidad ni consulta la hora civil. Las pausas no generan deuda.
struct Animo {
  using Azar = uint32_t (*)(uint32_t, uint32_t);
  enum Fase { BASE, EXPLORA, PIENSA, PENA, RECUPERA };
  Fase fase = BASE, origen = BASE;
  uint32_t transcurrido = 0, duracion = 0, penaMs = 0;
  uint32_t ultima = 0;
  bool solo = false;  // hace rato que nadie lo toca: la pena solo aparece así

  bool activo() const { return fase != BASE; }
  Fase gesto() const { return fase == RECUPERA ? origen : fase; }
  Emocion visible(Emocion base) const {
    if (gesto() == PENA) return TRISTE;
    if (gesto() == PIENSA) return SERIO;
    if (gesto() == EXPLORA) return CONTENTO;
    return base;
  }

  void programar(uint32_t ahora, Azar azar) {
    ultima = ahora;
    penaMs = 0;
    pasar(BASE, azar(BITO_ANIMO_MIN_MS, BITO_ANIMO_MAX_MS));
  }

  void pensar(uint32_t ahora, uint32_t tristeza) {
    ultima = ahora;
    penaMs = tristeza;
    pasar(PIENSA, BITO_PENSATIVO_MS);
  }

  void actualizar(uint32_t ahora, bool prioridad, bool pausa, bool libre, Azar azar) {
    const uint32_t delta = ahora - ultima;
    ultima = ahora;
    if (!duracion || (prioridad && activo())) return programar(ahora, azar);
    if (prioridad || pausa || (!activo() && !libre)) return;
    transcurrido += delta;
    if (transcurrido < duracion) return;
    if (fase == BASE) {
      const uint32_t opcion = azar(0, 2);
      if (!opcion) return programar(ahora, azar);
      if (opcion == 1) return pasar(EXPLORA, BITO_EXPLORAR_MS);
      pensar(ahora, solo && azar(0, 2) == 0 ? azar(BITO_TRISTE_MIN_MS, BITO_TRISTE_MAX_MS) : 0);
    } else if (fase == PIENSA && penaMs) {
      pasar(PENA, penaMs);
    } else if (fase == RECUPERA) {
      programar(ahora, azar);
    } else {
      origen = fase;
      pasar(RECUPERA, BITO_RECUPERAR_MS);
    }
  }

 private:
  void pasar(Fase nueva, uint32_t tiempo) {
    fase = nueva;
    transcurrido = 0;
    duracion = tiempo;
  }
};
