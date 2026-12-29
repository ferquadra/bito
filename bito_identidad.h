#pragma once
#include <stdint.h>
#include <stddef.h>
#include "bito_config.h"
#include "bito_incubacion.h"

namespace Vida {
enum Temperamento { CURIOSO, TRANQUILO, JUGUETON, CARINOSO };
struct Paleta { uint32_t piel, borde, panza, mejilla; };
constexpr Paleta paletas[] = {
  {0x55d7b6, 0x218b77, 0xbdf1d7, 0xf18491},
  {0x41d5ce, 0x217f86, 0xbaf4ed, 0xfb8795},
  {0xb1df72, 0x60883a, 0xe6f7be, 0xf38979},
  {0x87d4fa, 0x3975a2, 0xd5f3ff, 0xfa8ea4},
  {0xc3aff3, 0x7860a4, 0xeee2ff, 0xf77da1},
  {0xffbc90, 0xae634c, 0xffe9c8, 0xeb7080}
};

// Generador v1: cada dominio tiene su propia entrada, sin RNG compartido.
inline uint64_t derivar(uint64_t semilla, uint64_t dominio) {
  uint64_t z = semilla + dominio * 0x9e3779b97f4a7c15ULL;
  z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
  z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
  return z ^ (z >> 31);
}

struct Rasgos {
  int color, hoja, ojo, registro, aire, favorito;
  Temperamento caracter;
  uint64_t temas[3];
};

inline Rasgos generarV1(uint64_t id) {
  const uint64_t aspecto = derivar(id, 1), voz = derivar(id, 3);
  return {int(aspecto % 6), int((aspecto >> 8) % 9) - 4, int((aspecto >> 16) % 3) - 1,
          94 + int(voz % 13), int((voz >> 8) % 13) - 6, int(derivar(id, 4) % 3),
          Temperamento(derivar(id, 2) % 4), {derivar(id, 5), derivar(id, 6), derivar(id, 7)}};
}

// Mismo tamaño y offsets de v1. Antes el último byte solo distinguía el ensayo.
constexpr uint32_t FORMATO_V1 = 0x42495401, FORMATO = 0x42495402;
constexpr uint8_t ENSAYO = 1, JOVEN_INICIAL = 2, CAMBIO_VISIBLE = 4;
struct Ficha {
  uint64_t id, edadMs, actividadMs, revision;
  uint32_t formato, cuidados;
  uint8_t generador, etapa, felicidad, marcas;
  uint32_t crc;

  bool jovenInicial() const {
    return formato == FORMATO_V1 ? etapa == JUVENTUD : (marcas & JOVEN_INICIAL) != 0;
  }
  bool transformacionPendiente() const { return marcas & CAMBIO_VISIBLE; }
  uint64_t inicioJuventud() const { return jovenInicial() ? 0 : CRECER_MS; }
  uint64_t inicioVejez() const { return inicioJuventud() + JUVENTUD_MS; }
  uint64_t edadEtapa() const {
    if (etapa == VEJEZ) return edadMs - inicioVejez();
    if (etapa == JUVENTUD) return edadMs - inicioJuventud();
    return etapa == NINEZ ? edadMs - NACER_MS : edadMs;
  }
  bool avanzar(uint64_t ms, bool despierto) {
    if (formato == FORMATO_V1) {
      if (jovenInicial()) marcas |= JOVEN_INICIAL;
      formato = FORMATO;
    }
    edadMs += ms;
    if (despierto) actividadMs += ms;
    const uint8_t previa = etapa;
    if (edadMs >= inicioVejez()) etapa = VEJEZ;
    else if (edadMs >= inicioJuventud()) etapa = JUVENTUD;
    else if (etapa == HUEVO) {
      if (edadMs >= plazoNacer(cuidados)) {
        // El nacimiento anticipado conserva el reloj de etapas posterior.
        if (edadMs < NACER_MS) edadMs = NACER_MS;
        etapa = NINEZ;
      }
    } else if (edadMs >= NACER_MS) etapa = NINEZ;
    if (etapa != previa && etapa >= JUVENTUD) marcas |= CAMBIO_VISIBLE;
    return previa == HUEVO && etapa == NINEZ;
  }
  uint32_t comprobar() const {
    const auto *p = reinterpret_cast<const uint8_t *>(this);
    uint32_t valor = UINT32_MAX;
    for (size_t i = 0; i < offsetof(Ficha, crc); ++i) {
      valor ^= p[i];
      for (int b = 0; b < 8; ++b)
        valor = (valor >> 1) ^ ((valor & 1) ? 0xedb88320u : 0u);
    }
    return ~valor;
  }
  bool valida() const {
    if (formato == FORMATO_V1 ? marcas > 1 || etapa > JUVENTUD :
        formato != FORMATO || marcas > 7) return false;
    if (etapa < JUVENTUD && (jovenInicial() || transformacionPendiente())) return false;
    return generador == 1 && id && revision &&
           ((etapa == VEJEZ && edadMs >= inicioVejez()) ||
            (etapa == JUVENTUD && edadMs >= inicioJuventud()) ||
            (etapa == HUEVO && edadMs < NACER_MS) ||
            (etapa == NINEZ && edadMs >= NACER_MS)) && bool(marcas & ENSAYO) == BITO_FAST_TEST &&
           actividadMs <= edadMs && felicidad <= 100 &&
           crc == comprobar();
  }
};
static_assert(sizeof(Ficha) == 48 && offsetof(Ficha, crc) == 44, "Formato de ficha v1");

inline Ficha nueva(uint64_t id, uint64_t revision) {
  Ficha f = {id, 0, 0, revision, FORMATO, 0, 1, HUEVO, BITO_FELICIDAD_INICIAL, BITO_FAST_TEST, 0};
  f.crc = f.comprobar();
  return f;
}

inline int ultima(const Ficha &a, const Ficha &b) {
  if (!a.valida()) return b.valida() ? 1 : -1;
  return b.valida() && b.revision > a.revision ? 1 : 0;
}

inline bool corte(bool encendido, bool marcaPrevia, bool fichaRTC) {
  return encendido && !marcaPrevia && !fichaRTC;
}

enum Fuente { PRIMERA, CORTE, RTC_VALIDA, FLASH_VALIDA, PROVISIONAL };
inline Fuente elegir(bool encendido, bool marcaPrevia, bool vacio, bool escritura,
                     const Ficha *flash, const Ficha &rtc) {
  const bool valida = rtc.valida();
  if (escritura && !valida && vacio) return PRIMERA;
  // PWR o batería agotada: conservar al individuo si hay ficha en flash.
  // El huevo nuevo queda reservado al comando USB ~N~.
  if (corte(encendido, marcaPrevia, valida) && flash) return FLASH_VALIDA;
  if (valida && (!flash || rtc.revision > flash->revision ||
      (rtc.revision == flash->revision && rtc.id == flash->id && rtc.edadMs >= flash->edadMs)))
    return RTC_VALIDA;
  return flash ? FLASH_VALIDA : PROVISIONAL;
}

void iniciar(bool encendido, bool marcaPrevia);
bool crearNuevo();
const Rasgos &rasgos();
const Ficha &estado();
bool puedeGuardar();
int felicidadInicial();
void cuidado();
void presentada();
bool actualizar(bool activa, int felicidad, bool guardar = false);
void informar();
}  // namespace Vida
