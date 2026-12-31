#pragma once

#include <stdint.h>
#include <string.h>

// Versitos que BITO inventa mientras lee. Cada palabra sabe su género y su
// familia, y las frases salen de moldes fijos. Todo el vocabulario es apto
// para chicos: ninguna combinación debe quedar fea ni triste.
namespace Versos {
using Azar = uint32_t (*)(uint32_t, uint32_t);

enum Familia : uint8_t { CIELO, AGUA, TIERRA, BICHO, CASA, IDEA };
struct Nombre { const char *uno, *varios; bool ella; Familia familia; };
constexpr Nombre NOMBRES[] = {
  {"sol", "soles", false, CIELO}, {"luna", "lunas", true, CIELO}, {"estrella", "estrellas", true, CIELO},
  {"nube", "nubes", true, CIELO}, {"cielo", "cielos", false, CIELO}, {"noche", "noches", true, CIELO},
  {"viento", "vientos", false, CIELO}, {"cometa", "cometas", false, CIELO},
  {"lluvia", "lluvias", true, AGUA}, {"mar", "mares", false, AGUA}, {"río", "ríos", false, AGUA},
  {"ola", "olas", true, AGUA}, {"barco", "barcos", false, AGUA}, {"gota", "gotas", true, AGUA},
  {"flor", "flores", true, TIERRA}, {"árbol", "árboles", false, TIERRA}, {"hoja", "hojas", true, TIERRA},
  {"semilla", "semillas", true, TIERRA}, {"piedra", "piedras", true, TIERRA}, {"bosque", "bosques", false, TIERRA},
  {"gato", "gatos", false, BICHO}, {"pájaro", "pájaros", false, BICHO}, {"pez", "peces", false, BICHO},
  {"grillo", "grillos", false, BICHO}, {"caracol", "caracoles", false, BICHO}, {"sapo", "sapos", false, BICHO},
  {"abeja", "abejas", true, BICHO}, {"tortuga", "tortugas", true, BICHO},
  {"pan", "panes", false, CASA}, {"casa", "casas", true, CASA}, {"libro", "libros", false, CASA},
  {"ventana", "ventanas", true, CASA}, {"taza", "tazas", true, CASA}, {"zapato", "zapatos", false, CASA},
  {"sombra", "sombras", true, IDEA}, {"sueño", "sueños", false, IDEA}, {"canción", "canciones", true, IDEA},
  {"risa", "risas", true, IDEA}, {"silencio", "silencios", false, IDEA}, {"abrazo", "abrazos", false, IDEA},
  {"cuento", "cuentos", false, IDEA}, {"tarde", "tardes", true, IDEA},
};
constexpr int CUANTOS = sizeof(NOMBRES) / sizeof(NOMBRES[0]);

struct Cualidad { const char *el, *ella; };
constexpr Cualidad CUALIDADES[] = {
  {"audaz", "audaz"}, {"azul", "azul"}, {"dulce", "dulce"}, {"feliz", "feliz"}, {"lento", "lenta"},
  {"dormido", "dormida"}, {"chiquito", "chiquita"}, {"valiente", "valiente"}, {"redondo", "redonda"},
  {"suave", "suave"}, {"curioso", "curiosa"}, {"brillante", "brillante"}, {"tibio", "tibia"},
  {"secreto", "secreta"}, {"inquieto", "inquieta"}, {"dorado", "dorada"}, {"distraído", "distraída"},
  {"amable", "amable"}, {"liviano", "liviana"}, {"risueño", "risueña"},
};
constexpr const char *HACE[] = {"canta", "baila", "sueña", "espera", "vuela", "brilla", "duerme", "ríe",
                                "viaja", "crece", "saluda", "juega", "susurra", "despierta"};
constexpr const char *HACEN[] = {"cantan", "bailan", "sueñan", "esperan", "vuelan", "brillan", "duermen", "ríen",
                                 "viajan", "crecen", "saludan", "juegan", "susurran", "despiertan"};
constexpr int HACERES = sizeof(HACE) / sizeof(HACE[0]);
constexpr const char *HACE_A[] = {"busca", "abraza", "guarda", "mira", "pinta", "sueña", "lleva"};
constexpr const char *ES[] = {"la vida", "la magia", "un juego", "un regalo", "la alegría", "una fiesta",
                              "un misterio", "un tesoro", "mi casa", "un cuento", "un abrazo", "una canción"};
// Materia rara para «un río de estrellas». La familia evita las obvias.
struct Materia { const char *de; Familia familia; };
constexpr Materia MATERIAS[] = {
  {"estrellas", CIELO}, {"nubes", CIELO}, {"luna", CIELO}, {"viento", CIELO}, {"luz", CIELO}, {"agua", AGUA},
  {"lluvia", AGUA}, {"hojas", TIERRA}, {"flores", TIERRA}, {"pan", CASA}, {"papel", CASA}, {"azúcar", CASA},
  {"silencio", IDEA}, {"sueños", IDEA}, {"música", IDEA}, {"cosquillas", IDEA}, {"risas", IDEA},
};
constexpr const char *CUANDO[] = {"Hoy", "Siempre", "Despacio", "Otra vez", "Afuera"};

enum Molde : uint8_t { ES_ALGO, SIEMPRE, HACE_ALGO, DE_ALGO, PAREJA, HACE_A_OTRO, COMO_ES, QUIEN, TIEMPO, JUNTOS, MOLDES };

constexpr int LARGO = 72, RECIENTES = 6, HUELLAS = 40;

// Misma raíz: «la risa ríe», «el sueño sueña», «la canción es una canción».
inline bool redunda(const Nombre &n, const char *otra) {
  const char *a = n.uno;
  if (strstr(otra, a)) return true;
  if (!strcmp(a, "risa") && (strstr(otra, "ríe") || strstr(otra, "risueñ") || strstr(otra, "risas"))) return true;
  if (!strcmp(a, "sueño") && (strstr(otra, "sueñ") || strstr(otra, "dorm") || strstr(otra, "duerme"))) return true;
  if (!strcmp(a, "canción") && (strstr(otra, "canta") || strstr(otra, "música"))) return true;
  if (!strcmp(a, "silencio") && (strstr(otra, "canta") || strstr(otra, "secret"))) return true;
  if (!strcmp(a, "abrazo") && strstr(otra, "abraza")) return true;
  return false;
}

struct Inventor {
  char texto[LARGO] = "";
  uint8_t molde = MOLDES;
  int8_t recientes[RECIENTES] = {-1, -1, -1, -1, -1, -1};
  uint8_t indice = 0;
  uint32_t huellas[HUELLAS] = {};
  uint8_t huella = 0;

  bool usada(int n) const {
    for (int r : recientes) if (r == n) return true;
    return false;
  }
  int nombre(Azar azar, int distinto = -1) const {
    for (;;) {
      const int n = int(azar(0, CUANTOS - 1));
      if (usada(n) || n == distinto) continue;
      if (distinto >= 0 && NOMBRES[n].familia == NOMBRES[distinto].familia) continue;
      return n;
    }
  }
  void recordar(int n) {
    recientes[indice] = int8_t(n);
    indice = uint8_t((indice + 1) % RECIENTES);
  }
  static uint32_t resumir(const char *t) {
    uint32_t h = 2166136261u;
    while (*t) h = (h ^ uint8_t(*t++)) * 16777619u;
    return h ? h : 1;
  }

  void poner(const char *p) { strncat(texto, p, LARGO - 1 - strlen(texto)); }
  void mayuscula() {
    const uint8_t a = uint8_t(texto[0]);
    if (a >= 'a' && a <= 'z') texto[0] = char(a - 32);
    else if (a == 0xC3 && uint8_t(texto[1]) >= 0xA0) texto[1] = char(uint8_t(texto[1]) - 32);
  }

  // Arma una frase. Devuelve false si salió redundante o repetida.
  bool probar(Azar azar, uint8_t m, int &a, int &b) {
    texto[0] = 0;
    b = -1;
    a = nombre(azar);
    const Nombre &x = NOMBRES[a];
    const char *el = x.ella ? "la " : "el ", *un = x.ella ? "una " : "un ";
    const char *hace = HACE[azar(0, HACERES - 1)];
    const Cualidad &c = CUALIDADES[azar(0, sizeof(CUALIDADES) / sizeof(CUALIDADES[0]) - 1)];
    const char *es = x.ella ? c.ella : c.el;
    switch (m) {
      case ES_ALGO: {
        const char *algo = ES[azar(0, sizeof(ES) / sizeof(ES[0]) - 1)];
        if (redunda(x, algo)) return false;
        poner(el), poner(x.uno), poner(" es "), poner(algo);
        break;
      }
      case SIEMPRE:
        if (redunda(x, es)) return false;
        poner(x.uno), poner(" siempre "), poner(es);
        break;
      case HACE_ALGO:
        if (redunda(x, hace)) return false;
        poner(el), poner(x.uno), poner(" "), poner(hace);
        break;
      case DE_ALGO: {
        const Materia &d = MATERIAS[azar(0, sizeof(MATERIAS) / sizeof(MATERIAS[0]) - 1)];
        if (d.familia == x.familia || redunda(x, d.de)) return false;
        poner(un), poner(x.uno), poner(" de "), poner(d.de);
        break;
      }
      case PAREJA:
        b = nombre(azar, a);
        poner(x.varios);
        // «Y» delante de i pasa a «e». Hoy ninguna empieza así, pero la regla queda.
        poner(NOMBRES[b].varios[0] == 'i' ? " e " : " y "), poner(NOMBRES[b].varios);
        break;
      case HACE_A_OTRO: {
        b = nombre(azar, a);
        const char *v = HACE_A[azar(0, sizeof(HACE_A) / sizeof(HACE_A[0]) - 1)];
        if (redunda(x, v) || redunda(NOMBRES[b], v)) return false;
        poner(el), poner(x.uno), poner(" "), poner(v);
        poner(NOMBRES[b].ella ? " una " : " un "), poner(NOMBRES[b].uno);
        break;
      }
      case COMO_ES:
        if (redunda(x, es)) return false;
        poner(un), poner(x.uno), poner(" "), poner(es);
        break;
      case QUIEN:
        if (redunda(x, hace)) return false;
        poner("¿Quién "), poner(hace), poner("? "), poner(x.ella ? "La " : "El "), poner(x.uno);
        break;
      case TIEMPO:
        if (redunda(x, hace)) return false;
        poner(CUANDO[azar(0, sizeof(CUANDO) / sizeof(CUANDO[0]) - 1)]);
        poner(" "), poner(hace), poner(" "), poner(el), poner(x.uno);
        break;
      default: {
        const char *hacen = HACEN[azar(0, HACERES - 1)];
        if (redunda(x, hacen)) return false;
        poner(x.varios), poner(" que "), poner(hacen);
        break;
      }
    }
    mayuscula();
    const uint32_t h = resumir(texto);
    for (uint32_t v : huellas) if (v == h) return false;
    return true;
  }

  // "cabe" decide si entra en el cartel. Nunca repite el molde anterior.
  template <typename Cabe>
  bool inventar(Azar azar, Cabe cabe) {
    uint8_t m = uint8_t(azar(0, MOLDES - 1));
    if (m == molde) m = uint8_t((m + azar(1, MOLDES - 1)) % MOLDES);
    for (int intento = 0; intento < 60; ++intento) {
      // Si un molde no entra, probar con otro antes que insistir.
      if (intento && intento % 12 == 0) {
        m = uint8_t((m + 1) % MOLDES);
        if (m == molde) m = uint8_t((m + 1) % MOLDES);
      }
      int a, b;
      if (!probar(azar, m, a, b) || !cabe(texto)) continue;
      molde = m;
      recordar(a);
      if (b >= 0) recordar(b);
      huellas[huella] = resumir(texto);
      huella = uint8_t((huella + 1) % HUELLAS);
      return true;
    }
    texto[0] = 0;
    return false;
  }
};
}  // namespace Versos
