#pragma once

#include <stdint.h>
#include <stddef.h>
#include "bito_config.h"
#include "bito_incubacion.h"

// Vigilia desde la última comida. El sueño no suma. Sin deuda ni castigo.
namespace Merienda {
enum Fase : uint8_t { CALMA, INDICIO, CRECE, ESPERA, GUARDA, COMIDA };

constexpr uint64_t INDICIO_MS = BITO_FAST_TEST ? 40000ULL : 2ULL * 3600000ULL;
constexpr uint64_t OFERTA_MS = BITO_FAST_TEST ? 60000ULL : 3ULL * 3600000ULL;
constexpr uint64_t HAMBRE_MS = BITO_FAST_TEST ? 80000ULL : 4ULL * 3600000ULL;
constexpr uint32_t INDICIO_DUR_MS = 2000;
constexpr uint32_t CALMA_INDICIO_MIN_MS = BITO_FAST_TEST ? 20000 : 20UL * 60000UL;
constexpr uint32_t CALMA_INDICIO_MAX_MS = BITO_FAST_TEST ? 28000 : 28UL * 60000UL;
constexpr uint32_t CRECE_MS = BITO_FAST_TEST ? 4000 : 8000;
constexpr uint32_t ESPERA_MS = BITO_FAST_TEST ? 10000 : 10UL * 60000UL;
constexpr uint32_t GUARDA_MS = 900;
constexpr uint32_t REOFERTA_MIN_MS = BITO_FAST_TEST ? 8000 : 30UL * 60000UL;
constexpr uint32_t REOFERTA_MAX_MS = BITO_FAST_TEST ? 12000 : 60UL * 60000UL;
constexpr uint32_t ESCALON_MIN_MS = BITO_FAST_TEST ? 3000 : 120000;
constexpr uint32_t ESCALON_MAX_MS = BITO_FAST_TEST ? 6000 : 300000;
constexpr uint32_t COMIDA_MS = 3500;
constexpr uint32_t ACERCAR_MS = 400;
constexpr int TALLOS = 4;
constexpr int MACETA_X = 168;
constexpr int MACETA_Y = 214;
constexpr int FRUTA_X = 168;
constexpr int FRUTA_Y = 118;
constexpr int FRUTA_R = 12;
// El táctil está calibrado hasta x≈161. La zona de toque es más ancha que el dibujo.
constexpr int TOQUE = 72;
constexpr int BOCA_X = 120;
constexpr int BOCA_Y = 168;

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
  bool tonoOferta = false;
  bool migradaHambre = false;
  uint32_t (*azar)(uint32_t, uint32_t) = nullptr;
  uint32_t semilla = 1;
  int8_t inclina[TALLOS] = {};
  uint8_t largo[TALLOS] = {};

  uint64_t hambre(uint64_t actividad) const {
    return actividad > actividadComida ? actividad - actividadComida : 0;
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

  void sembrar() {
    uint32_t z = semilla ? semilla : 1;
    if (azar) z = azar(1, 1000000);
    semilla = z;
    inclina[0] = 0;
    largo[0] = 78;
    for (int i = 1; i < TALLOS; ++i) {
      z = z * 1664525u + 1013904223u;
      int tilt = int(z % 25) - 12;
      if (tilt > -3 && tilt < 3) tilt = tilt < 0 ? -6 : 6;
      inclina[i] = int8_t(tilt);
      largo[i] = uint8_t(48 + (z >> 8) % 20);
    }
  }

  float avanceTallo(uint32_t ahora, int i) const {
    if (fase == ESPERA || fase == COMIDA) return 1.f;
    if (fase == GUARDA) {
      const float t = float(ahora - desde) / float(GUARDA_MS);
      return t >= 1.f ? 0.f : 1.f - t;
    }
    if (fase != CRECE) return 0.f;
    const float t = float(ahora - desde) / float(CRECE_MS);
    const float inicio = 0.16f + 0.16f * float(i);
    const float fin = inicio + 0.18f;
    if (t <= inicio) return 0.f;
    if (t >= fin) return 1.f;
    return (t - inicio) / (fin - inicio);
  }

  float avanceMaceta(uint32_t ahora) const {
    if (fase == ESPERA || fase == COMIDA) return 1.f;
    if (fase == GUARDA) {
      const float t = float(ahora - desde) / float(GUARDA_MS);
      return t >= 1.f ? 0.f : 1.f - t;
    }
    if (fase != CRECE) return 0.f;
    const float t = float(ahora - desde) / float(CRECE_MS);
    return t <= 0.f ? 0.f : (t >= 0.16f ? 1.f : t / 0.16f);
  }

  bool manzanaVisible(uint32_t ahora) const {
    if (fase == ESPERA || fase == COMIDA) return true;
    if (fase != CRECE) return false;
    return float(ahora - desde) / float(CRECE_MS) >= 0.86f;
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
    tonoOferta = false;
    migradaHambre = false;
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
          desde = ahora;
          tonoOferta = !ofertaConsumida && !migradaHambre;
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
        if (dt >= CRECE_MS) {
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
          actividadComida = actividad;
        }
        if (dt >= COMIDA_MS) {
          fase = CALMA;
          desde = ahora;
          registrada = false;
          ofertaConsumida = false;
          fraseHambre = false;
          migradaHambre = false;
          tonoOferta = false;
          avisoCambio = true;
          proximo = ahora + CALMA_INDICIO_MIN_MS;
        }
        return;
    }
  }

  bool empezarComida(uint32_t ahora) {
    if (fase != ESPERA) return false;
    fase = COMIDA;
    desde = ahora;
    registrada = false;
    comidaNueva = false;
    return true;
  }

  void fruta(uint32_t ahora, int &x, int &y, int &radio) const {
    x = FRUTA_X + inclina[TALLOS - 1];
    y = FRUTA_Y;
    radio = FRUTA_R;
    const uint32_t dt = ahora - desde;
    if (fase == CRECE) {
      const float t = float(dt) / float(CRECE_MS);
      radio = t < 0.86f ? 0 : int(FRUTA_R * ((t - 0.86f) / 0.14f) + 0.5f);
    } else if (fase == GUARDA) {
      const float t = dt >= GUARDA_MS ? 1.f : float(dt) / float(GUARDA_MS);
      radio = FRUTA_R - int(float(FRUTA_R) * t);
    } else if (fase == COMIDA) {
      if (dt < ACERCAR_MS) {
        const float t = float(dt) / float(ACERCAR_MS);
        const float u = t * t * (3.f - 2.f * t);
        const int origenX = FRUTA_X + inclina[TALLOS - 1];
        x = int(origenX + (BOCA_X - origenX) * u + 0.5f);
        y = int(FRUTA_Y + (BOCA_Y - FRUTA_Y) * u + 0.5f);
      } else {
        x = BOCA_X;
        y = BOCA_Y;
        if (dt < ACERCAR_MS + 700) radio = 9;
        else if (dt < ACERCAR_MS + 1500) radio = 5;
        else radio = 0;
      }
    }
  }

  bool enFruta(int px, int py, uint32_t ahora) const {
    if (!aceptaFruta()) return false;
    int x, y, r;
    fruta(ahora, x, y, r);
    const int mitad = TOQUE / 2;
    return px >= x - mitad && px <= x + mitad && py >= y - mitad && py <= y + mitad;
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
