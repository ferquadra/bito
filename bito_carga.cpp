#include <Arduino.h>
#include "bito_carga.h"
#include "bito_energia.h"

#include <HWCDC.h>

namespace Carga {
namespace {
DetectorCarga actual;
}

void iniciar() { actual = {}; }

void actualizar(uint32_t ahora, bool canto, uint8_t luz) {
  if (!BITO_CARGA_INDICADOR) return;
  bool usb = false;
#if defined(ARDUINO_USB_CDC_ON_BOOT) && ARDUINO_USB_CDC_ON_BOOT
  // El cargador de pared no enumera USB. isPlugged() solo suma la Mac.
  usb = HWCDC::isPlugged();
#endif
  actual.medir(ahora, Bateria::milivoltios(), Bateria::filtrada(), usb, canto, luz);
}

void simular(char comando, uint32_t ahora) {
  if (!BITO_CARGA_SIMULAR) return;
  if (comando == 'w') {
    actual.soltarSimulacion();
    return;
  }
  EstadoCarga nuevo = CARGA_DESCONOCIDA;
  if (comando == 'r') nuevo = CARGA_DESCONECTADA;
  else if (comando == 's') nuevo = CARGA_CARGANDO;
  else if (comando == 't') nuevo = CARGA_LLENA;
  else if (comando != 'u') return;
  actual.simular(nuevo, ahora);
}

void informar() {
  Serial.printf("carga=%u estable=%u mv=%u filtrada=%u usb=%d sesion=%d sim=%d llena_vista=%d\n",
                unsigned(actual.estado), unsigned(actual.estable), actual.mv, actual.filtrada,
                actual.usb, actual.sesion, actual.simulado, actual.fullChargeCelebrated);
}

const DetectorCarga &detector() { return actual; }
bool visible() {
  return BITO_CARGA_INDICADOR &&
         (actual.estable == CARGA_CARGANDO || actual.estable == CARGA_LLENA);
}
EstadoCarga mostrado() { return actual.estable; }
bool consumirCelebracion() { return actual.consumirCelebracion(); }
}  // namespace Carga
