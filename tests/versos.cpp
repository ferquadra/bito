#include <cassert>
#include <cstdio>
#include <cstring>
#include <set>
#include <string>
#include "../bito_mensajes.h"
#include "../bito_versos.h"

using namespace Versos;

static uint32_t semilla = 2027;
static uint32_t azar(uint32_t a, uint32_t b) {
  semilla = semilla * 1664525u + 1013904223u;
  return a + (semilla >> 8) % (b - a + 1);
}

int main(int c, char **) {
  Inventor v;
  Mensajes m;
  std::set<std::string> todas;
  std::string ultimas[HUELLAS];
  int moldes[MOLDES] = {}, fallas = 0;
  for (int ronda = 0; ronda < 20000; ++ronda) {
    const bool cinta = ronda % 5 == 0;
    const uint8_t antes = v.molde;
    // Con la cinta de carga entra poco: puede fallar y se reintenta al cuadro siguiente.
    if (!v.inventar(azar, [&](const char *t) { return m.cabe(t, cinta); })) {
      assert(cinta && ++fallas < 400 && !v.texto[0]);
      continue;
    }
    const std::string t = v.texto;
    assert(m.cabe(t.c_str(), cinta) && t.size() < LARGO - 1);
    assert(v.molde != antes && v.molde < MOLDES);
    ++moldes[v.molde];
    // Empieza con mayúscula o con signo, sin espacios dobles ni al final.
    const uint8_t a = uint8_t(t[0]);
    assert((a >= 'A' && a <= 'Z') || (a == 0xC3 && uint8_t(t[1]) < 0xA0) || a == 0xC2);
    assert(t.find("  ") == std::string::npos && t.back() != ' ');
    for (const auto &u : ultimas) assert(u != t);
    ultimas[ronda % HUELLAS] = t;
    // Concordancia: buscar el nombre después del artículo.
    for (const Nombre &n : NOMBRES) {
      const std::string s = " " + t + " ", malo = n.ella ? "l " : "a ";
      for (const char *art : {n.ella ? " El " : " La ", n.ella ? " el " : " la ", n.ella ? " Un " : " Una ",
                              n.ella ? " un " : " una "})
        assert(s.find(art + std::string(n.uno) + " ") == std::string::npos);
      if (v.molde == SIEMPRE || v.molde == COMO_ES)
        for (const Cualidad &q : CUALIDADES)
          if (strcmp(q.el, q.ella))
            assert(s.find(std::string(n.uno) + (v.molde == SIEMPRE ? " siempre " : " ") +
                          (n.ella ? q.el : q.ella) + " ") == std::string::npos);
    }
    for (const char *feo : {"risa ríe", "sueño sueña", "sueño duerme", "canción canta", "silencio canta",
                            "abrazo es un abrazo", "casa es mi casa", "cuento es un cuento", "sueño de sueños"})
      assert(t.find(feo) == std::string::npos);
    todas.insert(t);
    if (c > 1 && ronda < 60) puts(t.c_str());
  }
  for (int n : moldes) assert(n > 300);
  assert(todas.size() > 5000);
  if (c > 1) printf("%zu distintas\n", todas.size());
}
