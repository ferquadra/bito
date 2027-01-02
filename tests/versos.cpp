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
  // Rimas: desde la vocal acentuada, con diptongos y sin mirar la tilde.
  const struct { const char *palabra, *cola; } COLAS[] = {
    {"zapato", "ato"}, {"ratón", "on"}, {"volcán", "an"}, {"pan", "an"}, {"sueño", "eNo"}, {"cielo", "elo"}, {"río", "io"},
    {"sandía", "ia"}, {"pájaro", "ajaro"}, {"sol", "ol"}, {"luna", "una"}, {"reloj", "oj"}, {"puerta", "erta"},
    {"lluvia", "uvia"}, {"piano", "ano"}, {"robot", "ot"}, {"juego", "ego"}, {"deseo", "eo"}, {"búho", "uho"}};
  for (const auto &x : COLAS) {
    char sale[24];
    assert(final(x.palabra, sale) == int(strlen(x.cola)) && !strcmp(sale, x.cola));
  }
  // Vocabulario: sin repetidos, con plural bien formado y todo dibujable.
  Mensajes m;
  std::set<std::string> nombres;
  for (const Nombre &n : NOMBRES) {
    assert(nombres.insert(n.uno).second && m.cabe(n.uno, false));
    if (!n.varios) { assert(n.uno[0] >= 'A' && n.uno[0] <= 'Z'); continue; }
    const char u = n.varios[strlen(n.varios) - 1];
    assert(m.cabe(n.varios, false) && (u == 's'));
    // Una femenina que empieza con «a» acentuada llevaría «el».
    char sale[24];
    if (n.ella && n.uno[0] == 'a') assert(final(n.uno, sale) < int(strlen(n.uno)));
  }
  Inventor v;
  std::set<std::string> todas;
  bool planeta = false;
  std::string ultimas[HUELLAS];
  int moldes[MOLDES] = {}, fallas = 0;
  for (int ronda = 0; ronda < 20000; ++ronda) {
    const bool cinta = ronda % 5 == 0;
    const uint8_t antes = v.molde;
    // Con la cinta de carga entra poco: puede fallar y se reintenta al cuadro siguiente.
    if (!v.inventar(azar, [&](const char *t) { return m.cabe(t, cinta); })) {
      assert(cinta && ++fallas < 1200 && !v.texto[0]);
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
    // Los planetas van sin artículo, y «y» delante de i es «e».
    for (const Nombre &n : NOMBRES) if (!n.varios && t.find(n.uno) != std::string::npos) {
      planeta = true;
      for (const char *art : {"El ", "La ", "Un ", "Una ", " el ", " la ", " un ", " una "})
        assert(t.find(art + std::string(n.uno)) == std::string::npos);
    }
    assert(t.find(" y i") == std::string::npos && t.find(" y hi") == std::string::npos);
    todas.insert(t);
    if (c > 1 && ronda < 60) puts(t.c_str());
  }
  for (int n : moldes) assert(n > 60);  // «Más dulce que un pan» casi no entra
  assert(planeta && todas.size() > 15000);
  if (c > 1) printf("%zu distintas\n", todas.size());
}
