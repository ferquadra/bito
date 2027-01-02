#pragma once

#include <stddef.h>
#include <stdint.h>

// Cuentas que sobreviven a los apagones. Van en un espacio de memoria aparte:
// nunca lee ni escribe la ficha de vida, las canciones, las comidas ni los
// recuerdos. Si este espacio fallara, BITO sigue igual y las cuentas quedan
// en RAM.
namespace Diario {
constexpr uint32_t FORMATO = 0x42444101;  // "BDA" v1
constexpr uint32_t GUARDA_MS = 15UL * 60000;

struct Libreta {
  uint64_t id;
  uint32_t formato;
  uint32_t apagones;       // veces que se quedó sin energía
  uint32_t despiertoS;     // desde el último apagón, a través de reinicios
  uint32_t recordS;
  uint32_t mimos, regalos, canciones, libros, tormentas;
  uint32_t crc;

  uint32_t comprobar() const {
    uint32_t h = 2166136261u;
    const uint8_t *p = reinterpret_cast<const uint8_t *>(this);
    for (size_t i = 0; i < offsetof(Libreta, crc); ++i) h = (h ^ p[i]) * 16777619u;
    return h;
  }
  bool valida() const { return formato == FORMATO && crc == comprobar(); }

  // Empieza una cuenta nueva. Los cuidados que ya recibió valen como mimos.
  static Libreta nueva(uint64_t vida, uint32_t cuidados) {
    Libreta l = {};
    l.id = vida;
    l.formato = FORMATO;
    l.mimos = cuidados;
    return l;
  }
  // Un BITO nuevo en el mismo aparato no hereda los mimos, pero los apagones
  // son del aparato.
  void mudar(uint64_t vida, uint32_t cuidados) {
    if (id == vida) return;
    const uint32_t a = apagones, d = despiertoS, r = recordS;
    *this = nueva(vida, cuidados);
    apagones = a;
    despiertoS = d;
    recordS = r;
  }
  void apagon() {
    ++apagones;
    despiertoS = 0;
  }
  void pasar(uint32_t segundos) {
    despiertoS += segundos;
    if (despiertoS > recordS) recordS = despiertoS;
  }
};

// apagado: arrancó sin la marca que se pierde al quedarse sin energía.
void iniciar(uint64_t vida, uint32_t cuidados, bool apagado, bool puedeEscribir);
void actualizar(uint32_t ahora);
void guardar();
const Libreta &libreta();
void mimo();
void regalo();
void cancion();
void libro();
void tormenta();
void informar();
}  // namespace Diario
