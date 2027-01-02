#pragma once

#include <stdint.h>
#include <string.h>

// Versitos que BITO inventa mientras lee. Cada palabra sabe su género y su
// familia, y las frases salen de moldes fijos. Todo el vocabulario es apto
// para chicos: ninguna combinación debe quedar fea ni triste.
// Al sumar palabras, evitar las de doble sentido en la Argentina, y las femeninas
// que llevan «el» («águila», «hada»): acá el artículo sale del género.
namespace Versos {
using Azar = uint32_t (*)(uint32_t, uint32_t);

enum Familia : uint8_t { CIELO, AGUA, TIERRA, BICHO, CASA, RICO, PERSONAJE, IDEA };
// Los planetas son nombres propios: sin artículo y sin plural (varios nulo).
struct Nombre { const char *uno, *varios; bool ella; Familia familia; };
constexpr Nombre NOMBRES[] = {
  {"sol", "soles", false, CIELO}, {"luna", "lunas", true, CIELO}, {"estrella", "estrellas", true, CIELO},
  {"nube", "nubes", true, CIELO}, {"cielo", "cielos", false, CIELO}, {"noche", "noches", true, CIELO},
  {"viento", "vientos", false, CIELO}, {"cometa", "cometas", false, CIELO},
  {"planeta", "planetas", false, CIELO}, {"cohete", "cohetes", false, CIELO},
  {"galaxia", "galaxias", true, CIELO}, {"brisa", "brisas", true, CIELO},
  {"eclipse", "eclipses", false, CIELO}, {"satélite", "satélites", false, CIELO},
  {"arcoíris", "arcoíris", false, CIELO}, {"constelación", "constelaciones", true, CIELO},
  {"amanecer", "amaneceres", false, CIELO}, {"telescopio", "telescopios", false, CIELO},
  {"lucero", "luceros", false, CIELO}, {"meteorito", "meteoritos", false, CIELO},
  {"ovni", "ovnis", false, CIELO}, {"Marte", nullptr, false, CIELO}, {"Venus", nullptr, true, CIELO},
  {"Saturno", nullptr, false, CIELO}, {"Júpiter", nullptr, false, CIELO}, {"Neptuno", nullptr, false, CIELO},
  {"Mercurio", nullptr, false, CIELO}, {"Plutón", nullptr, false, CIELO},
  {"lluvia", "lluvias", true, AGUA}, {"mar", "mares", false, AGUA}, {"río", "ríos", false, AGUA},
  {"ola", "olas", true, AGUA}, {"barco", "barcos", false, AGUA}, {"gota", "gotas", true, AGUA},
  {"lago", "lagos", false, AGUA}, {"isla", "islas", true, AGUA}, {"playa", "playas", true, AGUA},
  {"velero", "veleros", false, AGUA}, {"charco", "charcos", false, AGUA}, {"cascada", "cascadas", true, AGUA},
  {"burbuja", "burbujas", true, AGUA}, {"arroyo", "arroyos", false, AGUA}, {"canoa", "canoas", true, AGUA},
  {"faro", "faros", false, AGUA}, {"puerto", "puertos", false, AGUA}, {"submarino", "submarinos", false, AGUA},
  {"iceberg", "icebergs", false, AGUA},
  {"flor", "flores", true, TIERRA}, {"árbol", "árboles", false, TIERRA}, {"hoja", "hojas", true, TIERRA},
  {"semilla", "semillas", true, TIERRA}, {"piedra", "piedras", true, TIERRA},
  {"bosque", "bosques", false, TIERRA}, {"montaña", "montañas", true, TIERRA},
  {"camino", "caminos", false, TIERRA}, {"jardín", "jardines", false, TIERRA},
  {"trébol", "tréboles", false, TIERRA}, {"girasol", "girasoles", false, TIERRA},
  {"cactus", "cactus", false, TIERRA}, {"hongo", "hongos", false, TIERRA}, {"rama", "ramas", true, TIERRA},
  {"valle", "valles", false, TIERRA}, {"duna", "dunas", true, TIERRA}, {"volcán", "volcanes", false, TIERRA},
  {"nido", "nidos", false, TIERRA}, {"huerta", "huertas", true, TIERRA},
  {"margarita", "margaritas", true, TIERRA}, {"jazmín", "jazmines", false, TIERRA},
  {"ombú", "ombúes", false, TIERRA}, {"ceibo", "ceibos", false, TIERRA}, {"selva", "selvas", true, TIERRA},
  {"desierto", "desiertos", false, TIERRA}, {"puente", "puentes", false, TIERRA},
  {"gato", "gatos", false, BICHO}, {"pájaro", "pájaros", false, BICHO}, {"pez", "peces", false, BICHO},
  {"grillo", "grillos", false, BICHO}, {"caracol", "caracoles", false, BICHO}, {"sapo", "sapos", false, BICHO},
  {"abeja", "abejas", true, BICHO}, {"tortuga", "tortugas", true, BICHO}, {"perro", "perros", false, BICHO},
  {"conejo", "conejos", false, BICHO}, {"oso", "osos", false, BICHO}, {"zorro", "zorros", false, BICHO},
  {"búho", "búhos", false, BICHO}, {"ratón", "ratones", false, BICHO}, {"elefante", "elefantes", false, BICHO},
  {"jirafa", "jirafas", true, BICHO}, {"mariposa", "mariposas", true, BICHO},
  {"hormiga", "hormigas", true, BICHO}, {"pato", "patos", false, BICHO}, {"rana", "ranas", true, BICHO},
  {"ardilla", "ardillas", true, BICHO}, {"colibrí", "colibríes", false, BICHO},
  {"hornero", "horneros", false, BICHO}, {"carpincho", "carpinchos", false, BICHO},
  {"caballo", "caballos", false, BICHO}, {"oveja", "ovejas", true, BICHO},
  {"pollito", "pollitos", false, BICHO}, {"lechuza", "lechuzas", true, BICHO}, {"mono", "monos", false, BICHO},
  {"león", "leones", false, BICHO}, {"tigre", "tigres", false, BICHO}, {"cebra", "cebras", true, BICHO},
  {"koala", "koalas", false, BICHO}, {"panda", "pandas", false, BICHO}, {"lobo", "lobos", false, BICHO},
  {"erizo", "erizos", false, BICHO}, {"canguro", "canguros", false, BICHO},
  {"luciérnaga", "luciérnagas", true, BICHO}, {"vaquita", "vaquitas", true, BICHO},
  {"oruga", "orugas", true, BICHO}, {"dinosaurio", "dinosaurios", false, BICHO},
  {"loro", "loros", false, BICHO}, {"cisne", "cisnes", false, BICHO}, {"flamenco", "flamencos", false, BICHO},
  {"camello", "camellos", false, BICHO}, {"ballena", "ballenas", true, BICHO},
  {"delfín", "delfines", false, BICHO}, {"pulpo", "pulpos", false, BICHO}, {"foca", "focas", true, BICHO},
  {"cangrejo", "cangrejos", false, BICHO}, {"pingüino", "pingüinos", false, BICHO},
  {"medusa", "medusas", true, BICHO}, {"ñandú", "ñandúes", false, BICHO}, {"tucán", "tucanes", false, BICHO},
  {"yaguareté", "yaguaretés", false, BICHO}, {"quirquincho", "quirquinchos", false, BICHO},
  {"hipopótamo", "hipopótamos", false, BICHO}, {"cocodrilo", "cocodrilos", false, BICHO},
  {"mamut", "mamuts", false, BICHO}, {"camaleón", "camaleones", false, BICHO},
  {"golondrina", "golondrinas", true, BICHO}, {"caballito", "caballitos", false, BICHO},
  {"perezoso", "perezosos", false, BICHO},
  {"casa", "casas", true, CASA}, {"libro", "libros", false, CASA}, {"ventana", "ventanas", true, CASA},
  {"taza", "tazas", true, CASA}, {"zapato", "zapatos", false, CASA}, {"almohada", "almohadas", true, CASA},
  {"silla", "sillas", true, CASA}, {"mesa", "mesas", true, CASA}, {"puerta", "puertas", true, CASA},
  {"lámpara", "lámparas", true, CASA}, {"reloj", "relojes", false, CASA}, {"llave", "llaves", true, CASA},
  {"sombrero", "sombreros", false, CASA}, {"bufanda", "bufandas", true, CASA},
  {"botón", "botones", false, CASA}, {"paraguas", "paraguas", false, CASA},
  {"cuchara", "cucharas", true, CASA}, {"tetera", "teteras", true, CASA}, {"lápiz", "lápices", false, CASA},
  {"mochila", "mochilas", true, CASA}, {"guitarra", "guitarras", true, CASA},
  {"tambor", "tambores", false, CASA}, {"piano", "pianos", false, CASA}, {"campana", "campanas", true, CASA},
  {"bici", "bicis", true, CASA}, {"tren", "trenes", false, CASA}, {"globo", "globos", false, CASA},
  {"barrilete", "barriletes", false, CASA}, {"espejo", "espejos", false, CASA},
  {"manta", "mantas", true, CASA}, {"escalera", "escaleras", true, CASA}, {"carta", "cartas", true, CASA},
  {"juguete", "juguetes", false, CASA}, {"títere", "títeres", false, CASA}, {"trompo", "trompos", false, CASA},
  {"farol", "faroles", false, CASA}, {"violín", "violines", false, CASA},
  {"tobogán", "toboganes", false, CASA}, {"hamaca", "hamacas", true, CASA}, {"media", "medias", true, CASA},
  {"pan", "panes", false, RICO}, {"manzana", "manzanas", true, RICO}, {"frutilla", "frutillas", true, RICO},
  {"sandía", "sandías", true, RICO}, {"uva", "uvas", true, RICO}, {"naranja", "naranjas", true, RICO},
  {"limón", "limones", false, RICO}, {"caramelo", "caramelos", false, RICO},
  {"chocolate", "chocolates", false, RICO}, {"galletita", "galletitas", true, RICO},
  {"alfajor", "alfajores", false, RICO}, {"helado", "helados", false, RICO}, {"torta", "tortas", true, RICO},
  {"sopa", "sopas", true, RICO}, {"tostada", "tostadas", true, RICO}, {"mate", "mates", false, RICO},
  {"aceituna", "aceitunas", true, RICO}, {"zapallo", "zapallos", false, RICO},
  {"cereza", "cerezas", true, RICO}, {"fideo", "fideos", false, RICO},
  {"robot", "robots", false, PERSONAJE}, {"duende", "duendes", false, PERSONAJE},
  {"sirena", "sirenas", true, PERSONAJE}, {"pirata", "piratas", false, PERSONAJE},
  {"mago", "magos", false, PERSONAJE}, {"gigante", "gigantes", false, PERSONAJE},
  {"dragón", "dragones", false, PERSONAJE}, {"unicornio", "unicornios", false, PERSONAJE},
  {"astronauta", "astronautas", false, PERSONAJE}, {"marciano", "marcianos", false, PERSONAJE},
  {"payaso", "payasos", false, PERSONAJE}, {"princesa", "princesas", true, PERSONAJE},
  {"inventor", "inventores", false, PERSONAJE}, {"superhéroe", "superhéroes", false, PERSONAJE},
  {"sombra", "sombras", true, IDEA}, {"sueño", "sueños", false, IDEA}, {"canción", "canciones", true, IDEA},
  {"risa", "risas", true, IDEA}, {"silencio", "silencios", false, IDEA}, {"abrazo", "abrazos", false, IDEA},
  {"cuento", "cuentos", false, IDEA}, {"tarde", "tardes", true, IDEA}, {"idea", "ideas", true, IDEA},
  {"secreto", "secretos", false, IDEA}, {"juego", "juegos", false, IDEA}, {"eco", "ecos", false, IDEA},
  {"mañana", "mañanas", true, IDEA}, {"domingo", "domingos", false, IDEA}, {"verano", "veranos", false, IDEA},
  {"invierno", "inviernos", false, IDEA}, {"otoño", "otoños", false, IDEA},
  {"primavera", "primaveras", true, IDEA}, {"color", "colores", false, IDEA},
  {"sonrisa", "sonrisas", true, IDEA}, {"aventura", "aventuras", true, IDEA},
  {"sorpresa", "sorpresas", true, IDEA}, {"poema", "poemas", false, IDEA},
  {"suspiro", "suspiros", false, IDEA}, {"siesta", "siestas", true, IDEA}, {"melodía", "melodías", true, IDEA},
  {"historia", "historias", true, IDEA}, {"recuerdo", "recuerdos", false, IDEA},
  {"deseo", "deseos", false, IDEA}, {"viaje", "viajes", false, IDEA}, {"saludo", "saludos", false, IDEA},
  {"adivinanza", "adivinanzas", true, IDEA}, {"corazón", "corazones", false, IDEA},
};
constexpr int CUANTOS = sizeof(NOMBRES) / sizeof(NOMBRES[0]);

struct Cualidad { const char *el, *ella; };
constexpr Cualidad CUALIDADES[] = {
  {"audaz", "audaz"}, {"azul", "azul"}, {"dulce", "dulce"}, {"feliz", "feliz"}, {"valiente", "valiente"},
  {"suave", "suave"}, {"brillante", "brillante"}, {"amable", "amable"}, {"elegante", "elegante"},
  {"sonriente", "sonriente"}, {"gigante", "gigante"}, {"invisible", "invisible"},
  {"transparente", "transparente"}, {"veloz", "veloz"}, {"violeta", "violeta"}, {"verde", "verde"},
  {"celeste", "celeste"}, {"enorme", "enorme"}, {"musical", "musical"}, {"importante", "importante"},
  {"lento", "lenta"}, {"dormido", "dormida"}, {"chiquito", "chiquita"}, {"redondo", "redonda"},
  {"curioso", "curiosa"}, {"tibio", "tibia"}, {"secreto", "secreta"}, {"inquieto", "inquieta"},
  {"dorado", "dorada"}, {"distraído", "distraída"}, {"liviano", "liviana"}, {"risueño", "risueña"},
  {"travieso", "traviesa"}, {"tranquilo", "tranquila"}, {"viajero", "viajera"}, {"despeinado", "despeinada"},
  {"contento", "contenta"}, {"plateado", "plateada"}, {"mágico", "mágica"}, {"esponjoso", "esponjosa"},
  {"misterioso", "misteriosa"}, {"goloso", "golosa"}, {"tímido", "tímida"}, {"abrigado", "abrigada"},
  {"despierto", "despierta"}, {"rayado", "rayada"}, {"famoso", "famosa"}, {"perfumado", "perfumada"},
  {"mimoso", "mimosa"}, {"desordenado", "desordenada"}, {"colorido", "colorida"}, {"chistoso", "chistosa"},
  {"simpático", "simpática"}, {"sabio", "sabia"}, {"saltarín", "saltarina"}, {"bailarín", "bailarina"},
  {"juguetón", "juguetona"}, {"soñador", "soñadora"}, {"cantor", "cantora"}, {"dormilón", "dormilona"},
};
constexpr const char *HACE[] = {
  "canta", "baila", "sueña", "espera", "vuela", "brilla", "duerme", "ríe", "viaja", "crece", "saluda", "juega",
  "susurra", "despierta", "pasea", "sonríe", "bosteza", "salta", "gira", "flota", "silba", "piensa",
  "estornuda", "tararea", "aplaude", "patina", "navega", "se peina", "se esconde", "se asoma", "se disfraza",
  "se despereza", "se enamora", "toma mate", "toma sopa", "come helado", "come torta", "usa sombrero",
  "usa bigotes", "hace magia", "hace burbujas", "hace pan", "hace ruido", "da vueltas", "dice hola",
  "anda en bici", "lee cuentos", "toca el piano", "cuenta chistes", "junta hojas", "tiene hipo", "tiene sueño",
  "nada al revés", "corre carreras", "vende sueños",
};
constexpr const char *HACEN[] = {
  "cantan", "bailan", "sueñan", "esperan", "vuelan", "brillan", "duermen", "ríen", "viajan", "crecen",
  "saludan", "juegan", "susurran", "despiertan", "pasean", "sonríen", "bostezan", "saltan", "giran", "flotan",
  "silban", "piensan", "estornudan", "tararean", "aplauden", "patinan", "navegan", "se peinan", "se esconden",
  "se asoman", "se disfrazan", "se desperezan", "se enamoran", "toman mate", "toman sopa", "comen helado",
  "comen torta", "usan sombrero", "usan bigotes", "hacen magia", "hacen burbujas", "hacen pan", "hacen ruido",
  "dan vueltas", "dicen hola", "andan en bici", "leen cuentos", "tocan el piano", "cuentan chistes",
  "juntan hojas", "tienen hipo", "tienen sueño", "nadan al revés", "corren carreras", "venden sueños",
};
constexpr int HACERES = sizeof(HACE) / sizeof(HACE[0]);
static_assert(sizeof(HACE) == sizeof(HACEN), "cada verbo necesita su plural");
constexpr const char *HACE_A[] = {
  "busca", "abraza", "guarda", "mira", "pinta", "lleva", "dibuja", "invita a", "sigue a", "cuida", "trae",
  "oye", "copia", "regala", "esconde", "imagina", "inventa", "visita", "peina", "hamaca", "ama", "cura",
  "baña", "tapa",
};
constexpr const char *ES[] = {
  "la vida", "la magia", "un juego", "un regalo", "la alegría", "una fiesta", "un misterio", "un tesoro",
  "mi casa", "un cuento", "un abrazo", "una canción", "un secreto", "una sorpresa", "una aventura",
  "pura música", "un baile", "un poema", "un viaje", "un sueño", "un saludo", "una idea", "un deseo",
  "de chocolate", "de caramelo", "de algodón", "de colores", "de queso",
};
// Materia rara para «un río de estrellas». La familia evita las obvias.
struct Materia { const char *de; Familia familia; };
constexpr Materia MATERIAS[] = {
  {"estrellas", CIELO}, {"nubes", CIELO}, {"luna", CIELO}, {"viento", CIELO}, {"luz", CIELO}, {"agua", AGUA},
  {"lluvia", AGUA}, {"espuma", AGUA}, {"burbujas", AGUA}, {"nieve", AGUA}, {"arena", AGUA}, {"hojas", TIERRA},
  {"flores", TIERRA}, {"pétalos", TIERRA}, {"madera", TIERRA}, {"plumas", BICHO}, {"luciérnagas", BICHO},
  {"mariposas", BICHO}, {"lana", BICHO}, {"papel", CASA}, {"algodón", CASA}, {"cristal", CASA},
  {"botones", CASA}, {"letras", CASA}, {"pan", RICO}, {"azúcar", RICO}, {"chocolate", RICO},
  {"caramelo", RICO}, {"miel", RICO}, {"canela", RICO}, {"vainilla", RICO}, {"menta", RICO}, {"queso", RICO},
  {"harina", RICO}, {"mermelada", RICO}, {"silencio", IDEA}, {"sueños", IDEA}, {"música", IDEA},
  {"cosquillas", IDEA}, {"risas", IDEA}, {"colores", IDEA}, {"cuentos", IDEA}, {"abrazos", IDEA},
  {"secretos", IDEA},
};
constexpr const char *CUANDO[] = {
  "Hoy", "Siempre", "Despacio", "Otra vez", "Afuera", "A veces", "Ahora", "Mañana", "Bajito", "De noche",
  "Arriba", "Lejos", "Sin apuro", "De pronto", "Todavía", "En casa", "Al final",
};
// «Un pulpo en pijama»
constexpr const char *LUGARES[] = {
  "en pijama", "en bici", "en patines", "en pantuflas", "en paracaídas", "con sombrero", "con paraguas",
  "con medias", "con bigotes", "con lentes", "con bufanda", "con lunares", "con hipo", "de vacaciones",
  "de fiesta", "a upa", "en la luna", "en mi bolsillo", "en el jardín", "en la bañera", "en la playa",
  "en el circo", "en tren", "sin apuro",
};
// «¡Hola, luna!»
struct Saludo { const char *antes, *despues; };
constexpr Saludo SALUDOS[] = {
  {"¡Hola, ", "!"}, {"¡Buen día, ", "!"}, {"¡Gracias, ", "!"}, {"¡Salud, ", "!"}, {"¡Buen viaje, ", "!"},
  {"¡Te quiero, ", "!"}, {"¡Dale, ", "!"}, {"¡Feliz día, ", "!"}, {"¿Jugamos, ", "?"}, {"¿Dónde estás, ", "?"},
};
// «Soñé con un pulpo». También van con un planeta: «Soñé con Saturno».
constexpr const char *YO[] = {
  "Soñé con", "Hoy vi", "Dibujé", "Conocí", "Me saludó", "Si yo fuera", "Quiero ser", "Inventé", "Me visitó",
  "Había una vez", "Mi amigo es", "Encontré",
};
// «¿Cuándo duerme el sol?»
constexpr const char *DUDAS[] = {
  "¿Por qué", "¿Dónde", "¿Cuándo", "¿Cómo", "¿Con quién",
};

enum Molde : uint8_t { ES_ALGO, SIEMPRE, HACE_ALGO, DE_ALGO, PAREJA, HACE_A_OTRO, COMO_ES, QUIEN, TIEMPO, JUNTOS,
                       SALUDA, LUGAR, CUENTA, RIMA, MAS_QUE, DUDA, MOLDES };

constexpr int LARGO = 72, RECIENTES = 16, HUELLAS = 120;

inline bool empieza(const char *t, const char *con) { return !strncmp(t, con, strlen(con)); }

// Comparten la raíz: las cuatro primeras letras, o enteras si son cortas.
inline bool pariente(const char *a, const char *b, int largoB) {
  int i = 0;
  while (a[i] && i < largoB && a[i] == b[i]) ++i;
  return i >= 4 || (i == largoB && !a[i]);
}

// Misma familia de palabras: «la risa ríe», «el sueño sueña», «la canción es una canción».
inline bool redunda(const Nombre &n, const char *otra) {
  const char *a = n.uno;
  struct Par { const char *nombre, *raices[6]; };
  static const Par PARES[] = {
    {"risa", {"ríe", "risueñ", "risas", "sonr", "chist"}}, {"sonrisa", {"ríe", "risueñ", "risas"}},
    {"sueño", {"sueñ", "soñ", "dorm", "duerme", "bosteza"}}, {"siesta", {"dorm", "duerme", "sueñ", "soñ"}},
    {"canción", {"canta", "música", "musical", "tararea"}}, {"melodía", {"canta", "música", "musical", "tararea", "canción"}},
    {"silencio", {"canta", "secret", "silba", "música", "tararea", "ruido"}}, {"secreto", {"silencio"}},
    {"mago", {"magia", "mágic"}}, {"juego", {"jug", "juega"}}, {"juguete", {"juega", "juego"}},
    {"deseo", {"sueñ"}}, {"gigante", {"enorme"}}, {"viento", {"Despacio"}}, {"amanecer", {"De noche", "Mañana"}},
    {"perezoso", {"veloz"}}, {"poema", {"cuentos"}}, {"historia", {"cuent"}}, {"aventura", {"viaj"}}, {"barco", {"navega"}},
  };
  // Palabra por palabra.
  for (const char *p = otra; *p;) {
    int l = 0;
    while (p[l] && p[l] != ' ') ++l;
    if (pariente(a, p, l) || (n.varios && pariente(n.varios, p, l))) return true;
    for (const Par &q : PARES)
      if (!strcmp(a, q.nombre))
        for (const char *r : q.raices)
          if (r && empieza(p, r)) return true;
    p += l;
    while (*p == ' ') ++p;
  }
  return false;
}

// Final de la palabra desde la vocal acentuada: «zapato» da «ato», «ratón» da
// «on». Dos palabras riman si ese final es igual. Devuelve su largo.
inline int final(const char *t, char *sale) {
  char l[24];
  int n = 0, tilde = -1;
  bool debil[24] = {};
  for (const uint8_t *p = reinterpret_cast<const uint8_t *>(t); *p && n < 23; ++p) {
    if (*p != 0xC3) {
      l[n++] = char(*p);
      continue;
    }
    const uint8_t c = *++p;
    const char v = c == 0xA1 ? 'a' : c == 0xA9 ? 'e' : c == 0xAD ? 'i' : c == 0xB3 ? 'o' : c == 0xBA ? 'u' : 0;
    if (v) tilde = n;
    l[n++] = v ? v : c == 0xB1 ? 'N' : 'u';
  }
  l[n] = 0;
  auto vocal = [&](int i) { return i >= 0 && strchr("aeiou", l[i]); };
  for (int i = 0; i < n; ++i) debil[i] = l[i] == 'i' || l[i] == 'u';
  int k = tilde;
  if (k < 0) {
    // Llana si termina en vocal, n o s. Si no, aguda.
    int faltan = vocal(n - 1) || l[n - 1] == 'n' || l[n - 1] == 's' ? 2 : 1;
    for (int i = n - 1; i >= 0; --i) {
      if (!vocal(i)) continue;
      // Un diptongo cuenta como una sola vocal, y manda la fuerte.
      const bool junto = vocal(i - 1) && (debil[i] || debil[i - 1]);
      if (--faltan <= 0 || (!junto && i == 0)) {
        k = junto && debil[i] && !debil[i - 1] ? i - 1 : i;
        break;
      }
      if (junto) --i;
    }
    if (k < 0) for (k = 0; k < n && !vocal(k);) ++k;
  }
  strcpy(sale, l + k);
  return n - k;
}
inline bool riman(const Nombre &a, const Nombre &b) {
  char x[24], y[24];
  // Si una contiene a la otra («girasol» y «sol») no tiene gracia.
  return final(a.uno, x) >= 2 && final(b.uno, y) >= 2 && !strcmp(x, y) && !strstr(a.uno, b.uno) && !strstr(b.uno, a.uno);
}

template <typename T, int N> constexpr int cuantos(const T (&)[N]) { return N; }

struct Inventor {
  char texto[LARGO] = "";
  uint8_t molde = MOLDES;
  int16_t recientes[RECIENTES];
  uint8_t indice = 0;
  uint32_t huellas[HUELLAS] = {};
  uint8_t huella = 0;

  Inventor() { for (int16_t &r : recientes) r = -1; }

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
    recientes[indice] = int16_t(n);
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
    // Un planeta va sin artículo.
    const bool propio = !x.varios;
    const char *el = propio ? "" : x.ella ? "la " : "el ", *un = propio ? "" : x.ella ? "una " : "un ";
    auto elegir = [&](const char *const *lista, int n) { return lista[azar(0, uint32_t(n - 1))]; };
    auto cualidad = [&](bool ella) {
      const Cualidad &c = CUALIDADES[azar(0, cuantos(CUALIDADES) - 1)];
      return ella ? c.ella : c.el;
    };
    switch (m) {
      case ES_ALGO: {
        const char *algo = elegir(ES, cuantos(ES));
        if (redunda(x, algo)) return false;
        poner(el), poner(x.uno), poner(" es "), poner(algo);
        break;
      }
      case SIEMPRE: {
        const char *es = cualidad(x.ella);
        if (redunda(x, es)) return false;
        poner(x.uno), poner(" siempre "), poner(es);
        break;
      }
      case HACE_ALGO: {
        const char *hace = elegir(HACE, HACERES);
        if (redunda(x, hace)) return false;
        poner(el), poner(x.uno), poner(" "), poner(hace);
        break;
      }
      case DE_ALGO: {
        const Materia &d = MATERIAS[azar(0, cuantos(MATERIAS) - 1)];
        if (propio || d.familia == x.familia || redunda(x, d.de)) return false;
        poner(un), poner(x.uno), poner(" de "), poner(d.de);
        break;
      }
      case PAREJA: {
        b = nombre(azar, a);
        const Nombre &y = NOMBRES[b];
        if (propio || !y.varios) return false;
        // «Y» delante del sonido i pasa a «e»: «soles e islas», «e historias».
        const bool i = y.varios[0] == 'i' || (empieza(y.varios, "hi") && !empieza(y.varios, "hie"));
        poner(x.varios), poner(i ? " e " : " y "), poner(y.varios);
        break;
      }
      case HACE_A_OTRO: {
        b = nombre(azar, a);
        const Nombre &y = NOMBRES[b];
        const char *v = elegir(HACE_A, cuantos(HACE_A));
        if (redunda(x, v) || redunda(y, v)) return false;
        poner(el), poner(x.uno), poner(" "), poner(v);
        poner(!y.varios ? " " : y.ella ? " una " : " un "), poner(y.uno);
        break;
      }
      case COMO_ES: {
        const char *es = cualidad(x.ella);
        if (propio || redunda(x, es)) return false;
        poner(un), poner(x.uno), poner(" "), poner(es);
        break;
      }
      case QUIEN: {
        const char *hace = elegir(HACE, HACERES);
        if (redunda(x, hace)) return false;
        poner("¿Quién "), poner(hace), poner("? ");
        poner(propio ? "" : x.ella ? "La " : "El "), poner(x.uno);
        break;
      }
      case TIEMPO: {
        const char *hace = elegir(HACE, HACERES), *cuando = elegir(CUANDO, cuantos(CUANDO));
        if (redunda(x, hace) || redunda(x, cuando)) return false;
        poner(cuando), poner(" "), poner(hace), poner(" "), poner(el), poner(x.uno);
        break;
      }
      case JUNTOS: {
        const char *hacen = elegir(HACEN, HACERES);
        if (propio || redunda(x, hacen)) return false;
        poner(x.varios), poner(" que "), poner(hacen);
        break;
      }
      case SALUDA: {
        const Saludo &s = SALUDOS[azar(0, cuantos(SALUDOS) - 1)];
        poner(s.antes), poner(x.uno), poner(s.despues);
        break;
      }
      case LUGAR: {
        const char *donde = elegir(LUGARES, cuantos(LUGARES));
        if (redunda(x, donde)) return false;
        poner(un), poner(x.uno), poner(" "), poner(donde);
        break;
      }
      case CUENTA: {
        const char *yo = elegir(YO, cuantos(YO));
        if (redunda(x, yo)) return false;
        poner(yo), poner(" "), poner(un), poner(x.uno);
        break;
      }
      case RIMA: {
        // Cuenta las que riman y elige una.
        int n = 0;
        for (int i = 0; i < CUANTOS; ++i) n += i != a && !usada(i) && riman(x, NOMBRES[i]);
        if (!n) return false;
        int k = int(azar(0, uint32_t(n - 1)));
        for (b = 0;; ++b) if (b != a && !usada(b) && riman(x, NOMBRES[b]) && !k--) break;
        const Nombre &y = NOMBRES[b];
        const int forma = int(azar(0, 2));
        const char *otro = !y.varios ? "" : forma ? (y.ella ? "una " : "un ") : y.ella ? "la " : "el ";
        const bool i = !*otro && y.uno[0] == 'i';
        poner(forma ? un : el), poner(x.uno), poner(forma == 2 ? " con " : i ? " e " : " y "), poner(otro), poner(y.uno);
        break;
      }
      case MAS_QUE: {
        const char *es = cualidad(false);
        if (redunda(x, es)) return false;
        poner("más "), poner(es), poner(" que "), poner(un), poner(x.uno);
        break;
      }
      default: {
        const char *duda = elegir(DUDAS, cuantos(DUDAS)), *hace = elegir(HACE, HACERES);
        if (redunda(x, hace)) return false;
        poner(duda), poner(" "), poner(hace), poner(" "), poner(el), poner(x.uno), poner("?");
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
