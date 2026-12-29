// c++ -std=c++11 tests/carga.cpp -o build/test_carga && build/test_carga
#include <cassert>
#include "../bito_carga.h"
#include "../bito_mensajes.h"

int main() {
  DetectorCarga d;
  uint32_t t = 0;
  d.medir(t, 3800, 3800, false, false);
  assert(d.estado == CARGA_DESCONOCIDA || d.estado == CARGA_DESCONECTADA);

  // USB: sesión de carga estimada. 4,20 V solo no declara llena al instante
  // si venía de desconocido y alto: en ese caso se muestra llena sin celebrar.
  d = {};
  d.medir(0, 3900, 3900, true, false);
  assert(d.estado == CARGA_CARGANDO && d.sesion && !d.fullChargeCelebrated);
  for (t = 5000; t <= BITO_CARGA_LLENA_MS + 10000; t += 5000)
    d.medir(t, 4180, 4180, true, false);
  assert(d.estado == CARGA_LLENA);
  assert(d.consumirCelebracion());
  assert(!d.consumirCelebracion());
  assert(d.fullChargeCelebrated);

  d.medir(t + 5000, 4180, 4180, false, false);
  assert(d.estado == CARGA_LLENA && d.sesion);
  d.medir(t + 10000, 4180, 4180, false, false);
  assert(d.estado == CARGA_DESCONECTADA && !d.sesion && !d.fullChargeCelebrated);

  DetectorCarga tarde;
  tarde.medir(0, 3900, 3900, false, false);
  tarde.medir(5000, 3900, 3900, false, false);
  assert(tarde.estado == CARGA_DESCONECTADA && !tarde.sesion);
  tarde.medir(10000, 3900, 3900, true, false);
  assert(tarde.estado == CARGA_CARGANDO && tarde.sesion && tarde.usb);

  DetectorCarga arranque;
  arranque.medir(0, 4190, 4190, true, false);
  assert(arranque.estado == CARGA_LLENA);
  assert(!arranque.consumirCelebracion());
  assert(arranque.fullChargeCelebrated);

  DetectorCarga pared;
  pared.medir(0, 3700, 3700, false, false);
  pared.medir(5000, 3700, 3700, false, false);
  assert(pared.estado == CARGA_DESCONECTADA);
  for (t = 10000; t <= 60000; t += 5000)
    pared.medir(t, uint16_t(3700 + (t - 10000) / 50), uint16_t(3700 + (t - 10000) / 50), false, false);
  assert(pared.estado == CARGA_CARGANDO);

  DetectorCarga suave;
  suave.medir(0, 3720, 3720, false, false);
  for (t = 5000; t <= 25000; t += 5000)
    suave.medir(t, uint16_t(3720 + t / 800), uint16_t(3720 + t / 800), false, false);
  assert(suave.estado == CARGA_CARGANDO && suave.sesion && !suave.usb);

  DetectorCarga llenaQuieta;
  for (t = 0; t <= 60000; t += 5000) llenaQuieta.medir(t, 4200, 4200, false, false);
  assert(llenaQuieta.estado == CARGA_DESCONECTADA && !llenaQuieta.sesion);

  DetectorCarga luz;
  luz.medir(0, 3800, 3800, false, false, true);
  luz.medir(5000, 3800, 3800, false, false, true);
  for (t = 10000; t <= 40000; t += 5000) luz.medir(t, 3840, 3840, false, false, false);
  assert(luz.estado == CARGA_DESCONECTADA && !luz.sesion);

  DetectorCarga canto;
  canto.medir(0, 3750, 3750, false, false);
  canto.medir(5000, 3700, 3700, false, true);
  canto.medir(10000, 3700, 3700, false, true);
  for (t = 15000; t <= 45000; t += 5000) canto.medir(t, 3800, 3800, false, false);
  assert(canto.estado == CARGA_DESCONECTADA && !canto.sesion);

  DetectorCarga corte;
  corte.medir(0, 3720, 3720, false, false);
  for (t = 5000; t <= 25000; t += 5000)
    corte.medir(t, uint16_t(3720 + t / 800), uint16_t(3720 + t / 800), false, false);
  assert(corte.estado == CARGA_CARGANDO);
  for (t = 30000; t <= 55000; t += 5000)
    corte.medir(t, uint16_t(3760 - (t - 30000) / 100), uint16_t(3760 - (t - 30000) / 100), false, false);
  assert(corte.estado == CARGA_DESCONECTADA && !corte.sesion);

  LineaMensaje linea;
  assert(linea.preparar("¡Ya tengo energía!"));
  Mensajes m;
  assert(!m.cabe("¡Ya tengo energía!", true));
  assert(m.cabe("¡Hola!", true));
  assert(m.pedirExacta(FRASE_ENERGIA, 10, true));
  assert(m.actual && m.actual->texto[0]);
}
