#pragma once

#include <stdint.h>
#include <stddef.h>
#include "bito_config.h"
#include "bito_incubacion.h"

// Vigilia desde la última comida. El sueño no suma. Sin deuda ni castigo.
// Cada fruta baja una parte: con mucha hambre necesita más de una.
namespace Merienda {
enum Fase : uint8_t { CALMA, INDICIO, CRECE, ESPERA, GUARDA, COMIDA };

constexpr uint64_t INDICIO_MS = BITO_FAST_TEST ? 40000ULL : 2ULL * 3600000ULL;
constexpr uint64_t OFERTA_MS = BITO_FAST_TEST ? 60000ULL : 3ULL * 3600000ULL;
constexpr uint64_t HAMBRE_MS = BITO_FAST_TEST ? 80000ULL : 4ULL * 3600000ULL;
constexpr uint64_t FRUTA_MS = HAMBRE_MS * 2 / 5;  // cada fruta saca 40 puntos de 100
constexpr uint32_t INDICIO_DUR_MS = 2000;
constexpr uint32_t CALMA_INDICIO_MIN_MS = BITO_FAST_TEST ? 20000 : 20UL * 60000UL;
constexpr uint32_t CALMA_INDICIO_MAX_MS = BITO_FAST_TEST ? 28000 : 28UL * 60000UL;
constexpr uint32_t CRECE_MS = BITO_FAST_TEST ? 4000 : 3UL * 60000UL;
constexpr uint32_t CRECE_PEDIDA_MS = BITO_FAST_TEST ? 4000 : 25000;
constexpr uint32_t MACETA_MS = 1200;  // la maceta entra enseguida, el resto es la planta
constexpr uint32_t ESPERA_MS = BITO_FAST_TEST ? 10000 : 10UL * 60000UL;
constexpr uint32_t GUARDA_MS = 900;
constexpr uint32_t REOFERTA_MIN_MS = BITO_FAST_TEST ? 8000 : 30UL * 60000UL;
constexpr uint32_t REOFERTA_MAX_MS = BITO_FAST_TEST ? 12000 : 60UL * 60000UL;
constexpr uint32_t ESCALON_MIN_MS = BITO_FAST_TEST ? 3000 : 120000;
constexpr uint32_t ESCALON_MAX_MS = BITO_FAST_TEST ? 6000 : 300000;
constexpr uint32_t COMIDA_MS = 3500;
constexpr uint32_t ACERCAR_MS = 400;
constexpr uint32_t RETIRO_MS = 900;

// Cinco plantas distintas a la derecha de BITO, en píxeles de pantalla.
enum Especie : uint8_t { MANZANO, FRUTILLA, BANANO, PARRA, CACTUS, ESPECIES, NINGUNA };
constexpr int MACETA_X = 203, MACETA_Y = 229;
constexpr int BORDE_Y = MACETA_Y - 25;  // borde de la maceta, de donde nace la planta
constexpr float ALTO = 1.13f;
constexpr int FRUTA_R = 13;
struct Lugar { int8_t x, y; };
constexpr Lugar FRUTOS[ESPECIES] = {{-3, -70}, {-1, -35}, {-9, -70}, {1, -56}, {0, -94}};
// A la derecha de x≈161 la calibración del táctil es imprecisa. La zona llega
// hasta el borde y empieza donde puede caer un dedo apoyado sobre la fruta.
constexpr int TOQUE_X = 148, TOQUE_ALTO = 44;

struct Apetito {
  uint64_t id, actividadComida;
  uint32_t comidas, crc;

  uint32_t comprobar() const {
    const auto *p = reinterpret_cast<const uint8_t *>(this);
    uint32_t valor = UINT32_MAX;
    for (size_t i = 0; i < offsetof(Apetito, crc); ++i) {
      valor ^= p[i];
      for (int b = 0; b < 8; ++b)
        valor = (valor >> 1) ^ ((valor & 1) ? 0xedb88320u : 0u);
    }
    return ~valor;
  }
  bool valida() const { return id && crc == comprobar(); }
};

struct Escena {
  Fase fase = CALMA;
  uint32_t desde = 0;
  uint32_t proximo = 0;
  uint64_t actividadComida = 0;
  uint32_t comidas = 0;
  bool registrada = false;
  bool comidaNueva = false;
  bool ofertaConsumida = false;
  bool fraseHambre = false;
  bool avisoCambio = false;
  uint32_t (*azar)(uint32_t, uint32_t) = nullptr;
  uint32_t semilla = 1;
  uint8_t especie = NINGUNA;
  uint32_t tardaMs = CRECE_MS;
  // Boca en pantalla. La actualiza el sketch según el tamaño y el lugar de BITO.
  int bocaX = BITO_CENTER_X, bocaY = 168;

  uint64_t hambre(uint64_t actividad) const {
    return actividad > actividadComida ? actividad - actividadComida : 0;
  }

  // Hambre que le queda después de una fruta. Más de cuatro horas no suma deuda.
  uint64_t resto(uint64_t actividad) const {
    uint64_t h = hambre(actividad);
    if (h > HAMBRE_MS) h = HAMBRE_MS;
    return h > FRUTA_MS ? h - FRUTA_MS : 0;
  }

  bool pideFrase(uint64_t actividad, uint8_t etapa) const {
    return etapa != Vida::HUEVO && !fraseHambre && hambre(actividad) >= HAMBRE_MS;
  }

  void marcarFrase() {
    if (!fraseHambre) {
      fraseHambre = true;
      avisoCambio = true;
    }
  }

  bool frutaVisible() const {
    return fase == CRECE || fase == ESPERA || fase == GUARDA || fase == COMIDA;
  }

  bool manzanaLista() const { return fase == ESPERA; }

  bool aceptaFruta() const { return manzanaLista(); }

  // Otra planta cada vez: nunca la misma dos veces seguidas.
  void sembrar() {
    semilla = semilla * 1664525u + 1013904223u;
    const uint32_t z = azar ? azar(0, 999999) : semilla >> 8;
    if (especie >= ESPECIES) especie = uint8_t(z % ESPECIES);
    else especie = uint8_t((especie + 1 + z % (ESPECIES - 1)) % ESPECIES);
  }

  // 0 a 1. La maceta ocupa el primer 12 %.
  float crecimiento(uint32_t ahora) const {
    if (fase != CRECE) return frutaVisible() ? 1.f : 0.f;
    const uint32_t dt = ahora - desde;
    if (dt < MACETA_MS) return 0.12f * float(dt) / float(MACETA_MS);
    if (dt >= tardaMs) return 1.f;
    return 0.12f + 0.88f * float(dt - MACETA_MS) / float(tardaMs - MACETA_MS);
  }

  // Tamaño general: 1, salvo mientras se retira.
  float talla(uint32_t ahora) const {
    const uint32_t dt = ahora - desde;
    uint32_t inicio = 0;
    if (fase == COMIDA) inicio = COMIDA_MS - RETIRO_MS;
    else if (fase != GUARDA) return 1.f;
    if (dt <= inicio) return 1.f;
    const float t = float(dt - inicio) / float(RETIRO_MS);
    return t >= 1.f ? 0.f : 1.f - t;
  }

  void programar(uint32_t ahora, uint32_t minimo, uint32_t maximo) {
    const uint32_t espera = azar ? azar(minimo, maximo) : minimo;
    proximo = ahora + espera;
  }

  void reiniciar(uint64_t comida, uint32_t n, uint32_t ahora) {
    fase = CALMA;
    desde = ahora;
    actividadComida = comida;
    comidas = n;
    registrada = false;
    comidaNueva = false;
    ofertaConsumida = false;
    fraseHambre = false;
    avisoCambio = false;
    proximo = ahora;
    semilla = 1;
  }

  void ocultar(uint32_t ahora) {
    if (fase == COMIDA) return;
    if (frutaVisible() || fase == INDICIO) {
      fase = CALMA;
      desde = ahora;
      proximo = ahora;
    }
  }

  void actualizar(uint32_t ahora, uint64_t actividad, uint8_t etapa, bool libre) {
    comidaNueva = false;
    if (etapa == Vida::HUEVO) {
      fase = CALMA;
      return;
    }
    if (!libre && (fase == CALMA || fase == INDICIO)) {
      if (fase == INDICIO) ocultar(ahora);
      return;
    }

    const uint32_t dt = ahora - desde;
    switch (fase) {
      case CALMA: {
        const uint64_t ayuno = hambre(actividad);
        if (ayuno < INDICIO_MS) return;
        if (proximo && uint32_t(ahora - proximo) >= 0x80000000u) return;
        if (ayuno >= OFERTA_MS && libre) {
          fase = CRECE;
          tardaMs = CRECE_MS;
          desde = ahora;
          ofertaConsumida = true;
          avisoCambio = true;
          sembrar();
          return;
        }
        if (libre && ayuno < OFERTA_MS) {
          fase = INDICIO;
          desde = ahora;
        }
        return;
      }
      case INDICIO:
        if (dt >= INDICIO_DUR_MS) {
          fase = CALMA;
          desde = ahora;
          programar(ahora, CALMA_INDICIO_MIN_MS, CALMA_INDICIO_MAX_MS);
        }
        return;
      case CRECE:
        if (dt >= tardaMs) {
          fase = ESPERA;
          desde = ahora;
        }
        return;
      case ESPERA:
        if (dt >= ESPERA_MS) {
          fase = GUARDA;
          desde = ahora;
        }
        return;
      case GUARDA:
        if (dt >= GUARDA_MS) {
          fase = CALMA;
          desde = ahora;
          programar(ahora, REOFERTA_MIN_MS, REOFERTA_MAX_MS);
        }
        return;
      case COMIDA:
        if (!registrada && dt >= ACERCAR_MS + 1500) {
          registrada = true;
          comidaNueva = true;
          if (comidas < UINT32_MAX) ++comidas;
          actividadComida = actividad - resto(actividad);
        }
        if (dt >= COMIDA_MS) {
          fase = CALMA;
          desde = ahora;
          registrada = false;
          ofertaConsumida = false;
          fraseHambre = false;
          avisoCambio = true;
          proximo = ahora + CALMA_INDICIO_MIN_MS;
        }
        return;
    }
  }

  // Desde el menú crece rápido, tenga hambre o no. Con una ya puesta, no cambia.
  bool ofrecer(uint32_t ahora) {
    if (frutaVisible()) return false;
    fase = CRECE;
    desde = ahora;
    tardaMs = CRECE_PEDIDA_MS;
    sembrar();
    return true;
  }

  bool empezarComida(uint32_t ahora) {
    if (fase != ESPERA) return false;
    fase = COMIDA;
    desde = ahora;
    registrada = false;
    comidaNueva = false;
    return true;
  }

  // Fruto que se toca y que BITO se come, en pantalla.
  void fruta(uint32_t ahora, int &x, int &y, int &radio) const {
    const Lugar l = FRUTOS[especie < ESPECIES ? especie : MANZANO];
    x = MACETA_X + l.x;
    y = BORDE_Y + l.y;
    radio = FRUTA_R;
    const uint32_t dt = ahora - desde;
    if (fase == CRECE) {
      const float t = (crecimiento(ahora) - 0.86f) / 0.14f;
      radio = t <= 0.f ? 0 : int(float(FRUTA_R) * t + 0.5f);
    } else if (fase == GUARDA) {
      radio = int(float(FRUTA_R) * talla(ahora) + 0.5f);
    } else if (fase == COMIDA) {
      const float t = dt >= ACERCAR_MS ? 1.f : float(dt) / float(ACERCAR_MS);
      const float u = t * t * (3.f - 2.f * t);
      x = int(float(x) + float(bocaX - x) * u + 0.5f);
      y = int(float(y) + float(bocaY - y) * u + 0.5f);
      if (dt >= ACERCAR_MS) radio = dt < ACERCAR_MS + 700 ? 10 : dt < ACERCAR_MS + 1500 ? 6 : 0;
    }
  }

  bool enFruta(int px, int py, uint32_t ahora) const {
    if (!aceptaFruta()) return false;
    int x, y, r;
    fruta(ahora, x, y, r);
    return px >= TOQUE_X && py >= y - TOQUE_ALTO && py <= y + TOQUE_ALTO;
  }
};

struct Aviso {
  uint64_t id, actividadComida;
  uint32_t version;
  uint8_t ofertaConsumida, fraseHambre, reservado[2];
  uint32_t crc;

  uint32_t comprobar() const {
    const auto *p = reinterpret_cast<const uint8_t *>(this);
    uint32_t valor = UINT32_MAX;
    for (size_t i = 0; i < offsetof(Aviso, crc); ++i) {
      valor ^= p[i];
      for (int b = 0; b < 8; ++b)
        valor = (valor >> 1) ^ ((valor & 1) ? 0xedb88320u : 0u);
    }
    return ~valor;
  }
  bool valida() const { return id && version == 1 && crc == comprobar(); }
};

void iniciar(uint64_t id, bool escritura, uint64_t actividad, uint8_t etapa);
void desdeCero(uint64_t actividad);
const Escena &escena();
Escena &mutableEscena();
void guardarSiCome();
void guardarAvisos();
void informar();
}  // namespace Merienda
