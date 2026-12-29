#include <cassert>
#include <cstring>
#include "../bito_identidad.h"
#include "../bito_reloj.h"
#include "../bito_canto.h"

using namespace Vida;

int main() {
  assert(corte(true, false, false));
  assert(!corte(false, false, false));
  assert(!corte(true, true, false));
  assert(!corte(true, false, true));
  Ficha a = nueva(123, 1), b = nueva(123, 2);
  assert(a.valida() && ultima(a, b) == 1);
  assert(elegir(false, false, true, true, nullptr, {}) == PRIMERA);
  assert(elegir(true, false, false, true, &b, {}) == FLASH_VALIDA);
  assert(elegir(true, false, false, true, nullptr, {}) == PROVISIONAL);
  assert(elegir(true, true, false, true, &b, {}) == FLASH_VALIDA);
  assert(elegir(false, false, false, true, &b, {}) == FLASH_VALIDA);
  assert(elegir(false, true, false, true, &b, a) == FLASH_VALIDA);
  assert(elegir(false, true, false, true, &a, b) == RTC_VALIDA);
  assert(elegir(true, false, false, true, &b, b) == RTC_VALIDA);
  assert(elegir(true, false, false, false, &b, {}) == FLASH_VALIDA);
  assert(elegir(false, true, true, true, nullptr, b) == RTC_VALIDA);
  Ficha huevo = nueva(124, 3);
  assert(huevo.id != b.id && huevo.etapa == HUEVO && !huevo.edadMs &&
         !huevo.actividadMs && !huevo.cuidados &&
         huevo.felicidad == BITO_FELICIDAD_INICIAL);
  Ficha simulada = b;
  simulada.marcas ^= ENSAYO;
  simulada.crc = simulada.comprobar();
  assert(!simulada.valida());
  for (unsigned i = 0; i < sizeof(b); ++i) {
    Ficha rota = b;
    reinterpret_cast<uint8_t *>(&rota)[i] ^= 1;
    assert(!rota.valida() && ultima(a, rota) == 0 && ultima(rota, a) == 1);
  }
  assert(ultima({}, {}) == -1);
  HoraLocal reloj = {};
  constexpr uint64_t hora = 3600000;
  uint32_t previo = 0;
  int vueltas = 0;
  for (int dia = 0; dia < 400; ++dia) {
    reloj.fijar(1439, a.edadMs);
    a.avanzar(10 * hora, false);
    assert(reloj.segundoDelDia(a.edadMs) == 35940);
    reloj.fijar(dia % 2 ? 480 : 720, a.edadMs);
    a.avanzar(14 * hora, true);
    if (uint32_t(a.edadMs) < previo) ++vueltas;
    previo = a.edadMs;
  }
  assert(vueltas == 8 && a.edadMs == 400 * 24 * hora && a.actividadMs == 400 * 14 * hora);
  a.cuidados = 7;
  a.felicidad = 95;
  b = nueva(124, 3);
  assert(b.id != a.id && !b.edadMs && !b.actividadMs && !b.cuidados &&
         b.felicidad == BITO_FELICIDAD_INICIAL);
  unsigned colores = 0, caracteres = 0, favoritos = 0;
  for (uint64_t id = 1; id <= 512; ++id) {
    const auto r = generarV1(id);
    colores |= 1u << r.color;
    caracteres |= 1u << r.caracter;
    favoritos |= 1u << r.favorito;
    assert(r.hoja >= -4 && r.hoja <= 4 && r.ojo >= -1 && r.ojo <= 1);
    assert(r.temas[0] != r.temas[1] && r.temas[1] != r.temas[2] && r.temas[0] != r.temas[2]);
    Melodia m, repetida;
    m.componer(CANCION, uint32_t(r.temas[0]));
    m.aplicarVoz(r.registro, r.aire);
    repetida.componer(CHIRP_HAPPY, uint32_t(id));
    const auto otro = generarV1(id);
    repetida.componer(CANCION, uint32_t(otro.temas[0]));
    repetida.aplicarVoz(otro.registro, otro.aire);
    assert(!memcmp(m.notas, repetida.notas, sizeof(m.notas)));
    int ms = 0;
    for (auto &n : m.notas) {
      assert(n.duracionMs > 40 && n.pausaMs > 0 && n.inicioHz > 0 && n.finHz < 1600);
      ms += n.duracionMs + n.pausaMs;
    }
    assert(ms == 15000);
  }
  assert(colores == 63 && caracteres == 15 && favoritos == 7);
}
