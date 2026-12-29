#pragma once
#include "bito_incubacion.h"

namespace Vida {
// La ficha ya cambió. Solo la presentación espera a una vigilia diurna.
struct Crecimiento {
  static constexpr uint32_t DURACION = 3200;
  bool activo = false;
  uint32_t desde = 0;
  uint8_t escala = 100, oro = 0;

  bool actualizar(uint32_t ahora, uint8_t etapa, bool pendiente, bool puedeMostrar) {
    if (!pendiente || !puedeMostrar) activo = false;
    else if (!activo) {
      activo = true;
      desde = ahora;
    }
    const uint32_t dt = ahora - desde;
    const bool termino = activo && dt >= DURACION;
    if (termino) activo = false;
    const float t = !pendiente || termino ? 1.f : activo ? float(dt) / DURACION : 0.f;
    const float avance = t * t * (3.f - 2.f * t);
    escala = etapa == NINEZ ? 75 : etapa == JUVENTUD ? 75 + int(25 * avance + .5f) : 100;
    oro = etapa == VEJEZ ? int(100 * avance + .5f) : 0;
    return termino;
  }

  int local(int punto, int centro) const {
    return centro + (punto - centro) * 100 / escala;
  }
};
}  // namespace Vida
