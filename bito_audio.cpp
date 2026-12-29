#include <Arduino.h>
#include <ESP_I2S.h>
#include <atomic>
#include "bito_audio.h"
#include "bito_identidad.h"
#include "bito_partitura.h"
#include "es8311.h"

namespace AudioBito {
namespace {
constexpr int MCLK = 19, BCLK = 20, LRCK = 22, DOUT = 23;
// ESP_I2S del core 4.0.0 usa seis descriptores de 240 marcos (15 ms).
constexpr int MARCOS = 240, DESCRIPTORES = 6;
I2SClass salida;
Sintetizador sintetizador;
int16_t pcm[MARCOS * 2];
TaskHandle_t tarea = nullptr;
std::atomic<int> nivel{0};
std::atomic<bool> terminado{false}, fallo{false};
bool ocupado = false, huboCanto = false;
Canto pendiente = SIN_CANTO;
uint32_t ultimoFin = 0;
const char *const nombres[] = {"alegria", "caricia", "pregunta", "mensaje", "reposo", "tristeza",
                               "cancion", "golpecito", "preludio", "primer motivo",
                               "tema 1", "tema 2", "tema 3", "aviso maceta", "inventada"};
Melodia compuesta;  // la escribe el coordinador solo con la tarea en reposo
bool enCancion = false;
bool cancionCompleta = false;
std::atomic<bool> interrumpir{false};
bool habilitado = false;
// Permanece activa hasta el próximo pedido, incluso si ya terminó la edición.
std::atomic<bool> cancelar{true};

// Solo esta tarea espera al DMA. No accede al bus I2C, al LCD ni a la pose.
bool reproducir(const Melodia &melodia) {
  int niveles[DESCRIPTORES] = {};
  int bloque = 0, nota = 0, pos = 0, vacios = 0;
  // Dos bloques de silencio al encender el amplificador. Al final, vaciar
  // toda la cola DMA antes de apagarlo, incluso si termina a mitad de bloque.
  int entrada = 2;
  while (vacios <= DESCRIPTORES) {
    // Con el amplificador apagado purgar el DMA para no repetir un fragmento.
    if (cancelar.load()) nota = melodia.cantidad;
    int pico = 0;
    if (nota >= melodia.cantidad) ++vacios;
    for (int i = 0; i < MARCOS; ++i) {
      int16_t valor = 0;
      if (!entrada && nota < melodia.cantidad) {
        const NotaBito &n = melodia.notas[nota];
        valor = sintetizador.muestra(n, pos++);
        // Terminar la nota sin cortar la onda y omitir la pausa si hubo un gesto.
        if (pos >= n.duracionMs * Sintetizador::POR_MS && interrumpir.load()) {
          nota = melodia.cantidad;
        } else if (pos >= (n.duracionMs + n.pausaMs) * Sintetizador::POR_MS) {
          ++nota;
          pos = 0;
        }
      }
      pcm[i * 2] = pcm[i * 2 + 1] = valor;
      if (abs(valor) > pico) pico = abs(valor);
    }
    if (entrada) --entrada;
    if (salida.write(reinterpret_cast<const uint8_t *>(pcm), sizeof(pcm)) != sizeof(pcm))
      return false;
    // Publicar la envolvente del bloque que está sonando, no del recién escrito.
    niveles[bloque] = pico;
    bloque = (bloque + 1) % DESCRIPTORES;
    nivel.store(cancelar.load() ? 0 : niveles[bloque]);
  }
  return true;
}

void tareaAudio(void *) {
  for (;;) {
    uint32_t pedido = 0;
    if (xTaskNotifyWait(0, UINT32_MAX, &pedido, portMAX_DELAY) != pdTRUE) continue;
    static Melodia melodia;  // No ocupar la pila de la tarea con las 48 notas.
    const auto &perfil = Vida::rasgos();
    const Canto tipo = Canto(pedido);
    if (esTema(tipo)) {
      const auto &tema = Partituras::libro().temas[tipo - TEMA_1];
      const bool fragmento = Partituras::fragmentoPedido();
      const int frasesNinez = (!fragmento && Vida::estado().etapa < Vida::JUVENTUD) ? BITO_CANCION_FRASES_NINEZ : 0;
      const int edadPct = Vida::estado().etapa == Vida::VEJEZ ? 112 : 100;
      Partituras::interpretarVariante(tema, melodia, 0, fragmento, Partituras::variantePedida(),
                                      perfil.temas[tipo - TEMA_1], edadPct, frasesNinez);
    } else if (tipo == INVENTADA) {
      melodia = compuesta;
    } else {
      // g y el primer motivo siguen usando la canción de 1.1.
      melodia.componer(tipo, pedido >= CANCION ? uint32_t(perfil.temas[0]) : esp_random());
    }
    melodia.aplicarVoz(perfil.registro, perfil.aire);
    const bool ok = reproducir(melodia);
    digitalWrite(BITO_PA_CTRL, LOW);
    nivel.store(0);
    if (!ok) fallo.store(true);
    terminado.store(true);
  }
}
}  // namespace

void iniciar() {
  if (!BITO_AUDIO_ENABLED || !BITO_AUDIO_VOLUMEN) return;
  salida.setPins(BCLK, LRCK, DOUT, -1, MCLK);
  if (!salida.begin(I2S_MODE_STD, BITO_AUDIO_HZ, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
    Serial.println("I2S no disponible; BITO sigue sin sonido");
    return;
  }
  const es8311_clock_config_t reloj = {false, false, true, BITO_AUDIO_HZ * 256, BITO_AUDIO_HZ};
  es8311_handle_t dac = es8311_create(I2C_NUM_0, ES8311_ADDRESS_0);
  const bool listo = dac &&
      es8311_init(dac, &reloj, ES8311_RESOLUTION_16, ES8311_RESOLUTION_16) == ESP_OK &&
      es8311_voice_volume_set(dac, BITO_AUDIO_VOLUMEN, nullptr) == ESP_OK &&
      es8311_voice_mute(dac, false) == ESP_OK;
  // El driver solo mantiene la dirección del codec; no se reconfigura al cantar.
  if (dac) es8311_delete(dac);
  sintetizador.iniciar();
  if (!listo || xTaskCreate(tareaAudio, "bito-audio", 4096, nullptr, 2, &tarea) != pdPASS) {
    tarea = nullptr;
    salida.end();
    Serial.println("Parlante no disponible; BITO sigue sin sonido");
    return;
  }
  Serial.printf("ES8311 listo: %d Hz, volumen %d, solo salida\n", BITO_AUDIO_HZ, BITO_AUDIO_VOLUMEN);
}

bool disponible() { return tarea && !fallo.load(); }

// La tarea termina la purga y queda esperando una notificación antes de
// suspender el canal. No destruir la tarea ni reasignar buffers al volver.
bool pausar() {
  if (habilitado || ocupado) return false;
  digitalWrite(BITO_PA_CTRL, LOW);
  if (!disponible()) return true;
  if (i2s_channel_disable(salida.txChan()) == ESP_OK) return true;
  fallo.store(true);
  Serial.println("No se pudo pausar I2S");
  return false;
}

void reanudar() {
  if (disponible() && i2s_channel_enable(salida.txChan()) != ESP_OK) {
    fallo.store(true);
    Serial.println("No se pudo reactivar I2S");
  }
}

void habilitar(bool permitido) {
  if (habilitado == permitido) return;
  habilitado = permitido;
  if (permitido) return;
  pendiente = SIN_CANTO;
  cancelar.store(true);
  digitalWrite(BITO_PA_CTRL, LOW);
  nivel.store(0);
  enCancion = false;
}

bool permiteAutomatico(uint32_t ahora) {
  return !disponible() || (!ocupado && (!huboCanto || ahora - ultimoFin >= BITO_SILENCIO_MS));
}

void cantar(Canto tipo, bool interactivo) {
  if (!habilitado || !disponible() || tipo >= SIN_CANTO) return;
  if (ocupado) {
    // Solo queda pendiente el último gesto, sin acumular una cola de sonidos.
    if (interactivo) {
      pendiente = tipo;
      if (enCancion) interrumpir.store(true);
    }
    return;
  }
  ocupado = true;
  enCancion = esCancion(tipo);
  interrumpir.store(false);
  // Solo el coordinador puede encender el amplificador; una notificación
  // atrasada nunca puede volver a encenderlo durante el silencio.
  cancelar.store(false);
  digitalWrite(BITO_PA_CTRL, HIGH);
  xTaskNotify(tarea, uint32_t(tipo), eSetValueWithOverwrite);
  if (BITO_FAST_TEST || BITO_DEBUG) Serial.printf("Canto: %s\n", nombres[tipo]);
}

bool cantarInventada(const Melodia &melodia) {
  if (!habilitado || !disponible() || ocupado) return false;
  compuesta = melodia;
  cantar(INVENTADA);
  return true;
}

void actualizar(uint32_t ahora) {
  if (!ocupado || !terminado.load()) return;
  terminado.store(false);
  ocupado = false;
  if (enCancion && !fallo.load()) Serial.println(interrumpir.load() ? "Cancion interrumpida" : "Fin cancion");
  cancionCompleta = enCancion && !fallo.load() && !interrumpir.load();
  enCancion = false;
  huboCanto = true;
  ultimoFin = ahora;
  if (BITO_FAST_TEST || BITO_DEBUG || fallo.load())
    Serial.println(fallo.load() ? "Fallo de salida I2S" : "Fin canto I2S");
  if (pendiente != SIN_CANTO) {
    cantar(pendiente);
    pendiente = SIN_CANTO;
  }
}

float apertura() { return habilitado && !cancelar.load() ? nivel.load() / 11000.f : 0.f; }

bool consumirCancionCompleta() {
  const bool lista = cancionCompleta;
  cancionCompleta = false;
  return lista;
}
}  // namespace AudioBito
