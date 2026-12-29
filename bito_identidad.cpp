#include <Arduino.h>
#include <esp_timer.h>
#include <nvs.h>
#include "bito_identidad.h"

namespace Vida {
namespace {
RTC_NOINIT_ATTR Ficha retenida;
Ficha ficha;
Rasgos perfil;
nvs_handle_t espacio;
const char *const claves[] = {"a", "b"};
int vigente = -1;
bool escritura, pendiente;
uint64_t anterior, ultimoRTC, ultimoIntento;
const char *origen = "sin_datos";

uint64_t ahoraMs() { return uint64_t(esp_timer_get_time()) / 1000; }

bool leer(int i, Ficha &f) {
  size_t tam = sizeof(f);
  const esp_err_t r = nvs_get_blob(espacio, claves[i], &f, &tam);
  if (r == ESP_ERR_NVS_NOT_FOUND) return true;
  if (r != ESP_OK || tam != sizeof(f)) return false;
  // Una versión no reconocida no es un hueco libre.
  return f.crc != f.comprobar() || f.valida();
}

void copiarRTC() {
  ficha.crc = ficha.comprobar();
  retenida = ficha;
  ultimoRTC = anterior;
}

void guardar() {
  if (!escritura) return;
  ultimoIntento = anterior;
  const int destino = vigente == 0 ? 1 : 0;
  Ficha copia = ficha, prueba = {};
  ++copia.revision;
  copia.crc = copia.comprobar();
  pendiente = true;
  if (nvs_set_blob(espacio, claves[destino], &copia, sizeof(copia)) != ESP_OK ||
      nvs_commit(espacio) != ESP_OK || !leer(destino, prueba) ||
      !prueba.valida() || memcmp(&prueba, &copia, sizeof(copia))) {
    Serial.println("Vida: fallo al verificar guardado");
    return;
  }
  vigente = destino;
  ficha = copia;
  pendiente = false;
  copiarRTC();
}
}  // namespace

void iniciar(bool encendido, bool marcaPrevia) {
  anterior = ultimoIntento = ahoraMs();
  Ficha slots[2] = {};
  escritura = nvs_open(BITO_FAST_TEST ? "bito_ensayo" : "bito_vida", NVS_READWRITE, &espacio) == ESP_OK;
  bool vacio = true;
  if (escritura) {
    for (int i = 0; i < 2; ++i) {
      size_t tam = 0;
      if (nvs_get_blob(espacio, claves[i], nullptr, &tam) != ESP_ERR_NVS_NOT_FOUND) vacio = false;
      if (!leer(i, slots[i])) escritura = false;
    }
  }
  vigente = ultima(slots[0], slots[1]);
  const Fuente fuente = elegir(encendido, marcaPrevia, vacio, escritura,
                               vigente < 0 ? nullptr : &slots[vigente], retenida);
  if (fuente == RTC_VALIDA) {
    ficha = retenida;
    origen = "rtc";
  } else if (fuente == FLASH_VALIDA) {
    ficha = slots[vigente];
    origen = "nvs";
  } else {
    if (fuente == PROVISIONAL) escritura = false;
    uint64_t id;
    do { esp_fill_random(&id, sizeof(id)); }
    while (!id || id == slots[0].id || id == slots[1].id);
    ficha = nueva(id, vigente < 0 ? 1 : slots[vigente].revision + 1);
    origen = !escritura ? "provisional" : "primera";
  }
  const bool migrar = ficha.formato == FORMATO_V1;
  ficha.avanzar(0, false);
  perfil = generarV1(ficha.id);
  if (escritura) {
    copiarRTC();
    // Sembrar ambas copias del nuevo individuo solo tras verificar la primera.
    if (fuente == PRIMERA || vigente < 0) {
      guardar();
      if (!pendiente) guardar();
    } else if (migrar || !slots[1 - vigente].valida() || slots[1 - vigente].id != ficha.id ||
               slots[vigente].id != ficha.id) {
      guardar();
    }
  }
  informar();
}

bool crearNuevo() {
  if (!escritura) return false;
  const Ficha previa = ficha;
  const Rasgos perfilPrevio = perfil;
  const char *origenPrevio = origen;
  uint64_t id;
  do { esp_fill_random(&id, sizeof(id)); }
  while (!id || id == previa.id);
  ficha = nueva(id, previa.revision + 1);
  perfil = generarV1(ficha.id);
  origen = "comando";
  guardar();
  if (pendiente) {
    ficha = previa;
    perfil = perfilPrevio;
    origen = origenPrevio;
    copiarRTC();
    informar();
    return false;
  }
  guardar();
  informar();
  return true;
}

const Rasgos &rasgos() { return perfil; }
const Ficha &estado() { return ficha; }
bool puedeGuardar() { return escritura; }
int felicidadInicial() { return ficha.felicidad; }
void cuidado() { if (ficha.cuidados < UINT32_MAX) ++ficha.cuidados; }
void presentada() {
  if (!ficha.transformacionPendiente()) return;
  ficha.marcas &= ~CAMBIO_VISIBLE;
  if (escritura) {
    copiarRTC();
    guardar();
  }
}

bool actualizar(bool activa, int felicidad, bool forzar) {
  const uint64_t ahora = ahoraMs();
  const uint8_t anteriorEtapa = ficha.etapa;
  const bool nacio = ficha.avanzar(ahora - anterior, activa);
  const bool cambio = anteriorEtapa != ficha.etapa;
  anterior = ahora;
  ficha.felicidad = felicidad;
  if (escritura) {
    if (ahora - ultimoRTC >= 1000 || forzar || cambio) copiarRTC();
    if (cambio || forzar || ahora - ultimoIntento >= (pendiente ? 60000 : 900000)) guardar();
  }
  return nacio;
}

void informar() {
  Serial.printf("crecer_ms=%llu vejez_ms=%llu transformacion_pendiente=%d\n",
                (unsigned long long)ficha.inicioJuventud(), (unsigned long long)ficha.inicioVejez(),
                ficha.transformacionPendiente());
  Serial.printf("etapa=%u etapa_ms=%llu fase_huevo=%d nacer_ms=%u\n",
                unsigned(ficha.etapa), (unsigned long long)ficha.edadEtapa(),
                ficha.etapa == HUEVO ? int(fase(ficha.edadMs, plazoNacer(ficha.cuidados))) : -1,
                unsigned(plazoNacer(ficha.cuidados)));
  Serial.printf("vida=%016llx origen=%s rev=%llu nvs=%d pendiente=%d edad_ms=%llu actividad_ms=%llu "
                "cuidados=%u color=%d caracter=%d registro=%d aire=%d favorito=%d\n",
                (unsigned long long)ficha.id, origen, (unsigned long long)ficha.revision,
                escritura, pendiente, (unsigned long long)ficha.edadMs,
                (unsigned long long)ficha.actividadMs, unsigned(ficha.cuidados),
                perfil.color, int(perfil.caracter), perfil.registro, perfil.aire, perfil.favorito);
}
}  // namespace Vida
