#pragma once

#include "bito_config.h"

struct Energia {
  bool baja = false, critica = false;
  uint16_t filtrada = 0;

  void restaurar(bool bloqueo) {
    *this = Energia{};
    baja = critica = bloqueo;
  }

  // Cada lectura ya promedia ocho conversiones. Una muestra inválida o
  // bajo carga de audio no confirma una transición de energía.
  void medir(int mv, bool canto, bool permitirBloqueo) {
    if (mv < 2000 || mv > 4600 || canto) {
      bajos = criticos = altos = 0;
      return;
    }
    filtrada = filtrada ? (filtrada + mv) / 2 : mv;
    if (critica) {
      // Sondeos separados un minuto con luz y PA apagados. Solo inferencia
      // de banco: exigir subida adicional después del rebote y nivel sostenido.
      if (++reposos <= 2) {
        referencia = mv;
        return;
      }
      if (mv < referencia) referencia = mv;
      if (mv >= BITO_BAT_RECUPERADA && filtrada >= BITO_BAT_RECUPERADA &&
          mv >= referencia + 120) {
        if (++altos >= 5) restaurar(false);
      } else altos = 0;
      return;
    }
    bajos = mv <= BITO_BAT_BAJA && filtrada <= BITO_BAT_BAJA ? bajos + 1 : 0;
    criticos = mv <= BITO_BAT_CRITICA && filtrada <= BITO_BAT_CRITICA ? criticos + 1 : 0;
    altos = mv >= BITO_BAT_NORMAL && filtrada >= BITO_BAT_NORMAL ? altos + 1 : 0;
    if (bajos >= 3) baja = true;
    if (altos >= 3) baja = false;
    if (permitirBloqueo && criticos >= 3) restaurar(true);
  }

 private:
  unsigned bajos = 0, criticos = 0, altos = 0, reposos = 0;
  int referencia = 0;
};

namespace Bateria {
  void iniciar();
  void actualizar(bool luz, bool canto);
  void informar(bool historial);
  bool baja();
  bool bloqueada();
  uint16_t milivoltios();
  uint16_t filtrada();
  void esperarRecarga();
  uint64_t hastaControlUs();
}
