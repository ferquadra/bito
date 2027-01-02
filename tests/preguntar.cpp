#include <cassert>
#include <cstring>
#include "../bito_diario.h"
#include "../bito_mensajes.h"
#include "../bito_preguntar.h"

using namespace Preguntar;

int main() {
  // Energía: crece con el voltaje, de a cinco, entre 0 y 100.
  int previa = 0;
  for (int mv = 3000; mv < 4400; ++mv) {
    const int e = energia(mv);
    assert(e >= previa && e <= 100 && e % 5 == 0);
    previa = e;
  }
  assert(energia(3300) == 0 && energia(3740) == 50 && energia(4200) == 100);
  // El hambre alta es urgente. En lo demás, lo urgente es que esté baja.
  assert(color(HAMBRE, 95) == color(ENERGIA, 5) && color(HAMBRE, 5) == color(FELICIDAD, 95));
  assert(color(HAMBRE, 95) != color(HAMBRE, 5));

  // Pasa sola cada cuatro segundos. Sin plan no hay despedida.
  for (int plan = 0; plan < 2; ++plan) {
    Estado e;
    uint32_t t = UINT32_MAX - 9000;
    e.empezar(t, plan ? Menu::LIBRO : Menu::NADA);
    int vistas = 1, cambios = e.cambios;
    while (e.activo) {
      e.actualizar(t += 20);
      if (e.activo && e.cambios != cambios) {
        cambios = e.cambios;
        ++vistas;
      }
    }
    assert(vistas == (plan ? 8 : 7) && e.cumple == !!plan);
  }
  // Un toque adelanta. En la despedida, arranca el plan.
  Estado e;
  uint32_t t = 1000;
  e.empezar(t, Menu::CAMINAR);
  for (int i = 1; i < FICHAS; ++i) {
    e.dedo(t += 40, true);
    e.dedo(t += 40, true);
    e.dedo(t += 40, false);
    assert(e.ficha == i && e.activo && !e.cumple);
  }
  e.dedo(t += 40, true);
  e.dedo(t += 40, false);
  assert(!e.activo && e.cumple && e.plan == Menu::CAMINAR);
  // Cortar antes no deja nada pendiente.
  e.empezar(t, Menu::LIBRO);
  e.cerrar();
  assert(!e.cumple);
  // Apoyado tres segundos abre la técnica. Soltar no la cierra; otro toque sí.
  e.empezar(t, Menu::CANTAR);
  e.dedo(t, true);
  e.dedo(t + APOYADO_MS - 1, true);
  e.actualizar(t + FICHA_MS + 1);
  assert(!e.tecnica && e.ficha == NOMBRE);
  e.dedo(t += APOYADO_MS, true);
  assert(e.tecnica);
  e.dedo(t += 40, false);
  assert(e.activo);
  e.actualizar(t + TECNICA_MS - 100);
  assert(e.activo);
  e.dedo(t += 40, true);
  e.dedo(t += 40, false);
  assert(!e.activo && !e.cumple);

  // El plan sale de lo que se puede y no repite el anterior si hay otro.
  const Menu::Evento op[] = {Menu::CANTAR, Menu::JUGAR, Menu::LIBRO, Menu::CAMINAR};
  int veces[16] = {0};
  Menu::Evento antes = Menu::NADA;
  for (uint32_t i = 0; i < 4000; ++i) {
    const Menu::Evento p = elegirPlan(op, 4, antes, i * 2654435761u >> 7);
    assert(p != Menu::NADA && p != antes);
    ++veces[antes = p];
  }
  for (Menu::Evento p : op) assert(veces[p] > 600);
  assert(elegirPlan(op, 1, Menu::CANTAR, 5) == Menu::CANTAR && elegirPlan(op, 0, Menu::NADA, 5) == Menu::NADA);

  // Los cuatro anuncios entran en el cartel.
  LineaMensaje linea;
  for (Menu::Evento p : op) assert(linea.preparar(anuncio(p)));

  // Dibujo: por franjas igual que entero, sin salirse ni invadir a BITO.
  static uint16_t todo[240 * 241], tiras[240 * 241];
  const int VALORES[] = {-1, 0, 7, 58, 100, 999, 12345};
  for (int f = HAMBRE; f < FICHAS; ++f)
    for (int v : VALORES) {
      if (f <= FELICIDAD && v > 100) continue;
      if (v < 0 && f != ENERGIA) continue;
      const char *u = f >= EDAD && f <= REGALOS ? "regalos" : nullptr;
      memset(todo, 0, sizeof todo);
      memset(tiras, 0, sizeof tiras);
      Tela g{todo, 240, 240, 0};
      const Menu::Evento plan = op[(v + 1) % 4];
      dibujar(g, Ficha(f), v, u, 700, plan);
      for (int y = 0; y < 240; y += 40) {
        Tela s{tiras + y * 240, 240, 40, y};
        dibujar(s, Ficha(f), v, u, 700, plan);
      }
      assert(!memcmp(todo, tiras, sizeof todo) && !todo[240 * 240]);
      for (int y = 38; y < 240; ++y)
        for (int x = 0; x < 100; ++x) assert(!todo[y * 240 + x]);
    }

  // Diario: los apagones son del aparato; los mimos, de cada BITO.
  Diario::Libreta l = Diario::Libreta::nueva(77, 12);
  assert(l.mimos == 12 && !l.apagones);
  l.crc = l.comprobar();
  assert(l.valida());
  l.pasar(500);
  assert(!l.valida() && l.despiertoS == 500 && l.recordS == 500);
  l.apagon();
  l.pasar(100);
  assert(l.apagones == 1 && l.despiertoS == 100 && l.recordS == 500 && l.mimos == 12);
  l.regalos = 9;
  l.mudar(77, 99);
  assert(l.mimos == 12 && l.regalos == 9);
  l.mudar(78, 1);
  assert(l.id == 78 && l.mimos == 1 && !l.regalos && l.apagones == 1 && l.recordS == 500);
}
