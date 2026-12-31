#pragma once

#include <stdint.h>
#include "bito_config.h"

enum EstadoCarga : uint8_t { CARGA_DESCONECTADA, CARGA_CARGANDO, CARGA_LLENA, CARGA_DESCONOCIDA };

// Estimación a partir de ADC. El cargador de pared no enumera USB. No hay CHG_STAT ni VBUS.
struct DetectorCarga {
  EstadoCarga estado = CARGA_DESCONOCIDA;
  EstadoCarga estable = CARGA_DESCONECTADA;
  uint16_t mv = 0, filtrada = 0;
  bool usb = false;
  bool usbPrevio = false;
  bool usbDisponible = false;
  bool sesion = false;
  bool sesionUsb = false;
  bool fullChargeCelebrated = false;
  bool celebrar = false;
  bool simulado = false;
  uint32_t desdeEstado = 0;
  uint32_t desdeMuestra = 0;
  uint16_t referencia = 0;
  uint32_t desdeReferencia = 0;
  uint16_t picoSesion = 0;
  uint8_t usbAusencias = 0;
  bool cantoPrevio = false;
  uint8_t luz = 255;
  uint32_t luzDesde = 0;
  bool asentando = false;
  bool luzVista = false;

  void simular(EstadoCarga nuevo, uint32_t ahora) {
    if (!BITO_CARGA_SIMULAR) return;
    simulado = true;
    aplicar(nuevo, ahora, nuevo == CARGA_LLENA);
  }

  void soltarSimulacion() { simulado = false; }

  void medir(uint32_t ahora, uint16_t milivoltios, uint16_t filtro, bool usbHost, bool canto,
             uint8_t luzAhora = 255) {
    mv = milivoltios;
    filtrada = filtro ? filtro : milivoltios;
    usb = usbHost;
    usbDisponible = true;
    if (simulado || filtrada < 2000 || filtrada > 4600) return;
    if (canto) {
      cantoPrevio = true;
      return;
    }
    if (desdeMuestra && ahora - desdeMuestra < BITO_CARGA_MUESTRA_MS) return;
    desdeMuestra = ahora;
    const bool luzCambio = luzVista && luzAhora != luz;
    luz = luzAhora;
    luzVista = true;
    if (luzCambio) {
      asentando = true;
      luzDesde = ahora;
    } else if (ahora - luzDesde >= BITO_CARGA_ASIENTA_MS) asentando = false;
    if (!referencia || cantoPrevio || asentando) {
      // El canto y el cambio de luz mueven la tensión sin que haya cargador.
      cantoPrevio = false;
      referencia = filtrada;
      desdeReferencia = ahora;
      if (!usb) {
        if (!sesion && estado == CARGA_DESCONOCIDA) aplicar(CARGA_DESCONECTADA, ahora, false);
        return;
      }
    }

    const int delta = int(filtrada) - int(referencia);
    const uint32_t ventana = ahora - desdeReferencia;
    const bool sube = ventana >= BITO_CARGA_SUBIDA_MS && delta >= BITO_CARGA_SUBIDA_MV;
    const bool baja = ventana >= BITO_CARGA_SUBIDA_MS && delta <= -BITO_CARGA_BAJADA_MV;
    if (ventana >= BITO_CARGA_SUBIDA_MS) {
      referencia = filtrada;
      desdeReferencia = ahora;
    }

    if (usb) {
      usbAusencias = 0;
      if (!sesion || !usbPrevio) {
        sesion = sesionUsb = true;
        picoSesion = filtrada;
        if (estado != CARGA_LLENA) fullChargeCelebrated = false;
        // Arranque ya alto: mostrar verde sin celebrar. 4,20 V no prueba el fin de carga.
        if (estado == CARGA_DESCONOCIDA && filtrada >= BITO_CARGA_PLENA_MV)
          aplicar(CARGA_LLENA, ahora, false);
        else aplicar(CARGA_CARGANDO, ahora, false);
      }
      usbPrevio = true;
      if (filtrada > picoSesion) picoSesion = filtrada;
      if (estado == CARGA_CARGANDO && filtrada >= BITO_CARGA_PLENA_MV && !sube &&
          ahora - desdeEstado >= BITO_CARGA_LLENA_MS)
        aplicar(CARGA_LLENA, ahora, true);
      return;
    }

    // Un SOF perdido no corta la sesión. Hace falta otra muestra sin cable.
    if (sesionUsb) {
      if (++usbAusencias < 2) return;
      usbPrevio = false;
      usbAusencias = 0;
      sesion = sesionUsb = false;
      fullChargeCelebrated = false;
      aplicar(CARGA_DESCONECTADA, ahora, false);
      return;
    }

    // Cargador de pared: no hay USB. Solo la subida sostenida abre la sesión.
    if (sube) {
      if (!sesion) {
        sesion = true;
        sesionUsb = false;
        picoSesion = filtrada;
        fullChargeCelebrated = false;
      }
      aplicar(CARGA_CARGANDO, ahora, false);
      return;
    }
    if (sesion && estado == CARGA_CARGANDO && filtrada >= BITO_CARGA_ALTA_MV && !baja &&
        ahora - desdeEstado >= BITO_CARGA_LLENA_MS) {
      aplicar(CARGA_LLENA, ahora, true);
      return;
    }
    if (baja) {
      if (sesion && ahora - desdeEstado < BITO_CARGA_CORTE_MS) return;
      sesion = sesionUsb = false;
      fullChargeCelebrated = false;
      aplicar(CARGA_DESCONECTADA, ahora, false);
      return;
    }
    if (!sesion && estado == CARGA_DESCONOCIDA) aplicar(CARGA_DESCONECTADA, ahora, false);
  }

  bool consumirCelebracion() {
    const bool lista = celebrar;
    celebrar = false;
    return lista;
  }

 private:
  void aplicar(EstadoCarga nuevo, uint32_t ahora, bool puedeCelebrar) {
    if (nuevo == estado) {
      if (nuevo == CARGA_CARGANDO || nuevo == CARGA_LLENA) estable = nuevo;
      return;
    }
    const EstadoCarga previo = estado;
    estado = nuevo;
    desdeEstado = ahora;
    if (nuevo == CARGA_CARGANDO || nuevo == CARGA_LLENA) estable = nuevo;
    if (nuevo == CARGA_DESCONECTADA) estable = CARGA_DESCONECTADA;
    if (puedeCelebrar && previo == CARGA_CARGANDO && nuevo == CARGA_LLENA && !fullChargeCelebrated) {
      celebrar = true;
      fullChargeCelebrated = true;
    }
    if (nuevo == CARGA_LLENA && previo != CARGA_CARGANDO) fullChargeCelebrated = true;
  }
};

namespace Carga {
void iniciar();
void actualizar(uint32_t ahora, bool canto, uint8_t luz);
void simular(char comando, uint32_t ahora);
void informar();
const DetectorCarga &detector();
bool visible();
EstadoCarga mostrado();
bool consumirCelebracion();
}
