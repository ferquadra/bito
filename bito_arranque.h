#pragma once

#include <Arduino.h>
#include <esp_attr.h>
#include <esp_random.h>
#include <esp_system.h>
#include "bito_identidad.h"

namespace Arranque {
// Sonda de continuidad, no una identidad. No se inicializa al cargar el programa.
struct Marca {
  uint32_t firma, serie, numero, control;
};
static RTC_NOINIT_ATTR volatile Marca rtc;
static Marca actual;
static bool retenida;
static esp_reset_reason_t causa;

inline void informar() {
  Serial.printf("reset=%d rtc_previa=%d serie_rtc=%08x arranque=%u\n",
                int(causa), retenida, unsigned(actual.serie), unsigned(actual.numero));
}

inline void iniciar() {
  constexpr uint32_t firma = 0x42540101;
  causa = esp_reset_reason();
  const Marca previa = {rtc.firma, rtc.serie, rtc.numero, rtc.control};
  retenida = previa.firma == firma && previa.numero != 0 &&
             previa.control == ~(previa.serie ^ previa.numero);
  actual = {firma, retenida ? previa.serie : esp_random(),
            retenida ? previa.numero + 1u : 1u, 0};
  actual.control = ~(actual.serie ^ actual.numero);
  rtc.firma = 0;
  rtc.serie = actual.serie;
  rtc.numero = actual.numero;
  rtc.control = actual.control;
  rtc.firma = firma;
  informar();
}

// Solo para la prueba por USB. Consumir la secuencia sin ejecutar gestos.
inline bool comando(char c, uint32_t ahora, int felicidad) {
  static uint32_t inicio;
  static unsigned paso;
  if (paso && ahora - inicio > 1500) paso = 0;
  if (c == '~' && paso != 2 && paso != 3) {
    inicio = ahora;
    paso = 1;
    return true;
  }
  if (!paso) return false;
  if (paso == 1 && c == 'R') {
    paso = 2;
  } else if (paso == 1 && c == 'N') {
    paso = 3;
  } else {
    const bool reiniciar = paso == 2 && c == '~';
    const bool nuevo = paso == 3 && c == '~';
    paso = 0;
    if (reiniciar) {
      Vida::actualizar(false, felicidad, true);
      esp_restart();
    } else if (nuevo) {
      if (Vida::crearNuevo()) {
        Serial.println("Huevo nuevo");
        esp_restart();
      } else {
        Serial.println("Vida: no se pudo crear un huevo nuevo");
      }
    }
  }
  return true;
}
}  // namespace Arranque
