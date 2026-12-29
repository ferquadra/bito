#include <cassert>
#include <initializer_list>
#include "../bito_reloj.h"

int main() {
  HoraLocal reloj{};
  EditorHora e;
  assert(reloj.segundoDelDia(0) == -1 && !e.permiteAudio(-1));
  uint32_t t = UINT32_MAX - 300;
  int segundos = -1;
  auto botones = [&](int estado, uint32_t dt) {
    t += dt;
    e.actualizar(t, estado & 1, estado & 2, false, segundos);
  };
  auto pulsar = [&](int estado) {
    botones(estado, 1);
    botones(estado, 30);
  };
  pulsar(2); // BOOT sostenido al arrancar
  botones(2, 5000);
  assert(e.hora == 12 && e.minuto == 0 && e.campo == EditorHora::HORAS);
  pulsar(0);
  botones(1, 1);
  botones(1, 29);
  assert(e.hora == 12);
  botones(1, 1);
  assert(e.hora == 13);
  botones(1, 449);
  assert(e.hora == 13);
  botones(1, 1);
  assert(e.hora == 14);
  botones(1, 120);
  assert(e.hora == 15);
  botones(1, 1430);
  botones(1, 69);
  assert(e.hora == 16);
  botones(1, 1);
  assert(e.hora == 17);
  pulsar(0);
  e.hora = 0;
  pulsar(2);
  assert(e.hora == 23);
  pulsar(0);
  pulsar(1);
  assert(e.hora == 0);
  pulsar(0);
  pulsar(2);
  pulsar(0);
  for (int i = 0; i < 500; ++i) assert(e.tocar(true, t += 10) < 0);
  assert(e.campo == EditorHora::HORAS);
  assert(e.tocar(false, ++t) < 0 && e.campo == EditorHora::MINUTOS);
  assert(e.tocar(false, ++t) < 0 && e.campo == EditorHora::MINUTOS);
  pulsar(0);
  pulsar(2);
  assert(e.minuto == 59 && e.hora == 23);
  pulsar(0);
  pulsar(1);
  assert(e.minuto == 0 && e.hora == 23);
  pulsar(0);
  e.minuto = 30;
  e.tocar(true, ++t);
  int valor = e.tocar(false, ++t);
  assert(!e.abierto() && valor == 1410);
  reloj.fijar(valor, 12345);
  segundos = reloj.segundoDelDia(12345);
  assert(segundos == 84600 && !e.permiteAudio(segundos));
  assert(reloj.segundoDelDia(12344) == -1);
  pulsar(3);
  botones(3, 2999);
  assert(!e.abierto());
  botones(3, 1);
  botones(3, 3000);
  assert(e.abierto() && !e.permiteAudio(43200) && e.hora == 23 && e.minuto == 30);
  pulsar(1);
  assert(e.hora == 23);
  pulsar(0);
  pulsar(1);
  assert(e.hora == 0);
  pulsar(0);
  segundos = reloj.segundoDelDia(12345 + 36000);
  botones(0, 30000);
  assert(!e.abierto() && segundos == 84636);

  segundos = -1;
  pulsar(0);
  botones(0, 30000);
  assert(e.abierto() && !e.luz);
  e.tocar(true, ++t);
  e.tocar(false, ++t);
  assert(e.luz && e.campo == EditorHora::HORAS);
  e.abrir(43200, ++t, true);
  e.tocar(false, ++t);
  assert(e.campo == EditorHora::HORAS);

  EditorHora escena;
  assert(escena.permiteAudio(79199) && !escena.permiteAudio(79200));
  assert(!escena.permiteAudio(28799) && escena.permiteAudio(28800));
  for (int m = 0; m < 1440; ++m)
    assert(escena.permiteAudio(m * 60) == (m >= 480 && m < 1320));
  for (int m : {479, 1319, 1439}) {
    reloj.fijar(m, 0);
    assert(reloj.segundoDelDia(59999) == m * 60 + 59);
    assert(reloj.segundoDelDia(60000) == (m + 1) % 1440 * 60);
  }
  // 400 días de RTC, con y sin correcciones. El contador de interfaz
  // atraviesa ocho vueltas sin alterar la marcha de la hora local.
  HoraLocal continuo{};
  continuo.fijar(0, 0);
  int esperado = 0;
  for (int64_t ms = 0; ms < 400LL * 86400000; ms += 60000) {
    if (ms % (17LL * 86400000) == 0) {
      esperado = esperado == 0 ? 1260 : 0;
      reloj.fijar(esperado, ms);
    }
    assert(continuo.segundoDelDia(ms) == (ms / 1000) % 86400);
    assert(reloj.segundoDelDia(ms) == esperado * 60);
    escena.actualizar(uint32_t(ms), false, false, false, esperado * 60);
    assert(!escena.abierto());
    esperado = (esperado + 1) % 1440;
  }
}
