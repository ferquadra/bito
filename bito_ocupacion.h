#pragma once

#include <math.h>
#include <stdint.h>
#include "bito_config.h"
#include "bito_objetos.h"

// Lo que hace BITO cuando no pasa nada especial: pasea por la pantalla, se
// entretiene con cositas y lee un libro. Todo esto cede ante cualquier otra
// escena. No cambia felicidad, apetito ni recuerdos.
namespace Ocupacion {
enum Accion : uint8_t { NADA, CAMINA, ASOMA, HAMACA, ZAPATEA, MIRA, ESTIRA, ACCIONES };
enum Lectura : uint8_t { GUARDADO, SACA, LEE, CIERRA };
enum Pausa : uint8_t { LEYENDO, SE_ASOMBRA, SE_RIE, BOSTEZA, TE_MIRA, PAUSAS };

using Azar = uint32_t (*)(uint32_t, uint32_t);

constexpr uint32_t SACA_MS = 900, CIERRA_MS = 800, PAGINA_MS = 700, PAUSA_MS = 2600;
constexpr float PASO_PX_S = 21.f, APURO_PX_S = 48.f;
constexpr uint32_t PASO_MS = 420;
constexpr int TAPAS = 5;
constexpr int TRAMOS = 12;
constexpr uint32_t CAMINATA_MAX_MS = 150000;  // si algo la traba, se olvida

inline float suave(float t) { return t <= 0.f ? 0.f : t >= 1.f ? 1.f : t * t * (3.f - 2.f * t); }

struct Estado {
  float x = 0.f, destino = 0.f;   // corrimiento de BITO en píxeles
  bool apurado = false;
  Accion accion = NADA, ultima = NADA;
  uint32_t desde = 0, dura = 0, proxima = 0, reloj = 0;
  int8_t lado = 1;
  bool asomarse = false;          // al llegar al borde, mirar para afuera
  uint32_t sinPasear = 0;
  uint8_t vueltas = 0;            // tramos que faltan de una caminata prometida
  uint32_t caminata = 0;

  Lectura lectura = GUARDADO;
  uint32_t libroDesde = 0, libroProximo = 0, leeDesde = 0;
  bool libroProgramado = false, terminado = false, pedido = false;
  uint32_t paginaDesde = 0, paginaProxima = 0, paginas = 0;
  Pausa pausa = LEYENDO;
  uint32_t pausaDesde = 0, pausaProxima = 0;
  uint8_t tapa = 0;
  uint32_t versoProximo = 0, versoDesde = 0;
  bool comentado = false;
  uint16_t versos = 0;            // en esta lectura

  bool leyendo() const { return lectura != GUARDADO; }
  bool caminando() const { return fabsf(destino - x) > 0.6f; }
  bool centrado() const { return fabsf(x) < 4.f; }
  bool ocupado() const { return accion != NADA || leyendo() || caminando(); }

  void irAlCentro() {
    vueltas = 0;
    destino = 0.f;
    apurado = true;
    asomarse = false;
    if (accion != NADA) accion = NADA;
  }
  // Un contacto o una escena: se queda donde está.
  void frenar(uint32_t ahora, Azar azar) {
    vueltas = 0;
    destino = x;
    accion = NADA;
    asomarse = false;
    proxima = ahora + azar(4000, 9000);
  }
  void programarLibro(uint32_t ahora, uint32_t minimo, uint32_t maximo, Azar azar) {
    libroProximo = ahora + azar(minimo, maximo);
    libroProgramado = true;
  }
  bool venceLibro(uint32_t ahora) const {
    return libroProgramado && !leyendo() && plazoCumplido(ahora, libroProximo);
  }
  void abrirLibro(uint32_t ahora, Azar azar) {
    destino = x;
    vueltas = 0;
    accion = NADA;
    asomarse = false;
    lectura = SACA;
    libroDesde = ahora;
    terminado = pedido = false;
    paginas = 0;
    versos = 0;
    versoDesde = 0;
    paginaDesde = 0;
    pausa = LEYENDO;
    tapa = uint8_t((tapa + azar(1, TAPAS - 1)) % TAPAS);
  }
  void cerrarLibro(uint32_t ahora) {
    if (lectura != SACA && lectura != LEE) return;
    lectura = CIERRA;
    libroDesde = ahora;
    pausa = LEYENDO;
  }
  // De noche o al dormirse: sin animación.
  void olvidar() {
    lectura = GUARDADO;
    libroProgramado = false;
    vueltas = 0;
    accion = NADA;
    destino = x;
    asomarse = false;
    proxima = 0;
  }

  // Hace una mueca un rato después de leer algo.
  void comentar(uint32_t ahora, Pausa cual) {
    if (lectura != LEE || pausa != LEYENDO || paginaDesde) return;
    pausa = cual;
    pausaDesde = ahora;
  }

  // Devuelve true cuando terminó de guardar el libro.
  bool leer(uint32_t ahora, Azar azar) {
    const uint32_t dt = ahora - libroDesde;
    if (lectura == SACA && dt >= SACA_MS) {
      lectura = LEE;
      leeDesde = ahora;
      versoProximo = ahora + BITO_VERSO_PRIMERO_MS;
      paginaProxima = ahora + azar(16000, 30000);
      pausaProxima = ahora + azar(35000, 80000);
    } else if (lectura == LEE) {
      if (ahora - leeDesde >= BITO_LIBRO_MS) {
        terminado = true;
        cerrarLibro(ahora);
        return false;
      }
      if (paginaDesde && ahora - paginaDesde >= PAGINA_MS) paginaDesde = 0;
      if (pausa != LEYENDO) {
        if (ahora - pausaDesde >= PAUSA_MS) {
          pausa = LEYENDO;
          pausaProxima = ahora + azar(35000, 80000);
        }
      } else if (plazoCumplido(ahora, paginaProxima)) {
        paginaDesde = ahora ? ahora : 1;
        ++paginas;
        paginaProxima = ahora + azar(20000, 38000);
      } else if (!paginaDesde && plazoCumplido(ahora, pausaProxima)) {
        pausa = Pausa(azar(1, PAUSAS - 1));
        pausaDesde = ahora;
      }
    } else if (lectura == CIERRA && dt >= CIERRA_MS) {
      lectura = GUARDADO;
      proxima = ahora + azar(5000, 12000);
      return true;
    }
    return false;
  }

  void mover(float segundos, float tope) {
    if (destino > tope) destino = tope;
    if (destino < -tope) destino = -tope;
    const float falta = destino - x;
    if (fabsf(falta) <= 0.6f) {
      x = destino;
      apurado = false;
      return;
    }
    // Avanza a pasitos: rápido con el pie en el aire, lento al apoyar.
    const float fase = float(reloj % PASO_MS) / float(PASO_MS);
    const float v = (apurado ? APURO_PX_S : PASO_PX_S) * (0.45f + 0.85f * sinf(fase * float(M_PI)));
    const float d = v * segundos;
    x += falta > 0.f ? fminf(d, falta) : fmaxf(-d, falta);
  }

  // libre: nada más lo necesita. quieto: puede hacer cositas, pero sin caminar.
  void actualizar(uint32_t ahora, bool libre, bool quieto, float tope, Azar azar) {
    float paso = float(ahora - reloj) / 1000.f;
    if (paso > 0.2f) paso = 0.f;
    reloj = ahora;
    mover(paso, tope);
    if (vueltas && ahora - caminata > CAMINATA_MAX_MS) vueltas = 0;
    if (leyendo()) return;
    if (!libre) {
      if (accion != NADA && accion != CAMINA) accion = NADA;
      if (!proxima || plazoCumplido(ahora, proxima)) proxima = ahora + azar(3000, 8000);
      return;
    }
    if (accion == CAMINA) {
      if (caminando()) return;
      accion = NADA;
      sinPasear = ahora;
      proxima = ahora + (vueltas ? azar(300, 1100) : azar(4000, 11000));
      if (asomarse && !quieto) {
        asomarse = false;
        lado = x < 0.f ? -1 : 1;
        empezar(ASOMA, ahora, azar(5000, 9000));
      }
      return;
    }
    if (accion != NADA) {
      if (ahora - desde < dura) return;
      accion = NADA;
      proxima = ahora + (vueltas ? azar(300, 1100) : azar(3000, 9000));
      return;
    }
    if (caminando()) return;
    if (!proxima) proxima = ahora + azar(3000, 9000);
    if (!plazoCumplido(ahora, proxima)) return;
    if (vueltas) return cruzar(ahora, tope, azar);
    // Pasea cada uno a tres minutos. En el medio, alguna cosita en el lugar.
    if (!quieto && (ahora - sinPasear > 110000 || azar(1, 100) <= 40)) {
      pasear(ahora, tope, azar);
      return;
    }
    Accion a = Accion(azar(HAMACA, ESTIRA));
    if (a == ultima) a = a == ESTIRA ? HAMACA : Accion(a + 1);
    lado = azar(0, 1) ? 1 : -1;
    empezar(a, ahora, a == HAMACA ? azar(16000, 34000) : a == ZAPATEA ? azar(12000, 24000)
                      : a == MIRA ? azar(9000, 16000) : 4200);
  }

  void empezar(Accion a, uint32_t ahora, uint32_t tiempo) {
    accion = ultima = a;
    desde = ahora;
    dura = tiempo;
  }
  // Nunca elige el lugar en el que ya está. A veces va hasta el borde a espiar.
  void pasear(uint32_t ahora, float tope, Azar azar) {
    static const float LUGARES[5] = {-1.f, -0.55f, 0.f, 0.55f, 1.f};
    int validos[5], n = 0;
    for (int i = 0; i < 5; ++i)
      if (fabsf(LUGARES[i] * tope - x) > tope * 0.45f) validos[n++] = i;
    const int k = validos[azar(0, uint32_t(n - 1))];
    destino = LUGARES[k] * tope;
    asomarse = (k == 0 || k == 4) && azar(0, 1);
    apurado = false;
    empezar(CAMINA, ahora, 0);
  }

  // Una caminata a propósito: de punta a punta, algo más de un minuto.
  void caminar(uint32_t ahora, float tope, Azar azar) {
    vueltas = TRAMOS;
    caminata = ahora;
    cruzar(ahora, tope, azar);
  }
  void cruzar(uint32_t ahora, float tope, Azar azar) {
    --vueltas;
    destino = x > 0.f || (x == 0.f && azar(0, 1)) ? -tope : tope;
    // Dos veces espía por el borde. El último tramo termina en el centro.
    asomarse = vueltas == TRAMOS / 3 || vueltas == TRAMOS * 2 / 3;
    if (!vueltas) destino = 0.f;
    apurado = false;
    empezar(CAMINA, ahora, 0);
  }

  // 0 guardado, 1 abierto delante de la panza.
  float abierto(uint32_t ahora) const {
    const float dt = float(ahora - libroDesde);
    if (lectura == SACA) return suave(dt / float(SACA_MS));
    if (lectura == LEE) return 1.f;
    if (lectura == CIERRA) return 1.f - suave(dt / float(CIERRA_MS));
    return 0.f;
  }
};

// ---- Dibujo del libro ----
// Se ven las tapas desde afuera y el borde de las hojas por arriba. Las
// coordenadas son las del cuerpo grande y se achican con él.
inline void dibujarLibro(Objetos::Tela &g, const Estado &e, uint32_t ahora, float cx, float suelo,
                         float escala, float dy, uint16_t piel, uint16_t contorno) {
  const float u = e.abierto(ahora);
  if (u <= 0.01f) return;
  static const uint32_t TAPA[TAPAS] = {0xE4716B, 0x4FA3D9, 0xF0A94B, 0x5DB58A, 0x9A7BD0};
  static const uint32_t LOMO[TAPAS] = {0xBF4F4C, 0x377FB2, 0xCB8530, 0x3F9069, 0x775AAE};
  const float ancho = 0.35f + 0.65f * suave((u - 0.35f) / 0.65f);  // se abre al subir
  const Objetos::Marco m(cx, suelo + (5.f + (1.f - u) * 96.f) * escala + dy * escala * 0.4f, 0.f, escala, escala);
  const uint16_t hoja = Objetos::color(0xFFF8E6), sombra = Objetos::color(0xDCCFB4);
  const uint16_t tapa = Objetos::color(TAPA[e.tapa]), lomo = Objetos::color(LOMO[e.tapa]);
  const uint16_t dorado = Objetos::color(0xFFE7A0);
  const float w = 63.f * ancho;
  // Hojas: asoman por arriba de las tapas, con la curva de un libro abierto.
  for (int lado = -1; lado <= 1; lado += 2) {
    const float s = float(lado);
    const Objetos::Punto hojas[] = {{0, -66}, {s * w * .3f, -73}, {s * w * .62f, -74}, {s * (w - 4), -69},
                                    {s * (w - 4), -40}, {0, -40}};
    Objetos::forma(g, m, hojas, 6, hoja);
    const Objetos::Punto canto[] = {{s * 2, -63}, {s * w * .32f, -69}, {s * w * .62f, -70}, {s * (w - 4), -66},
                                    {s * (w - 4), -63}, {s * w * .32f, -66}, {s * 2, -60}};
    Objetos::forma(g, m, canto, 7, sombra);
  }
  // La hoja que pasa cruza en arco. Él lee hacia nuestra izquierda.
  if (e.paginaDesde && u > 0.98f) {
    const float t = suave(float(ahora - e.paginaDesde) / float(PAGINA_MS));
    const float px = -w * 0.9f + 1.8f * w * t, alto = 17.f * sinf(t * float(M_PI));
    const Objetos::Punto pagina[] = {{0, -62}, {px * .5f, -70 - alto}, {px, -70 - alto * 1.25f},
                                     {px, -56 - alto * .35f}, {px * .5f, -58}, {0, -52}};
    Objetos::forma(g, m, pagina, 6, sombra);
    const Objetos::Punto clara[] = {{0, -60}, {px * .5f, -68 - alto}, {px * .96f, -68 - alto * 1.2f},
                                    {px * .96f, -57 - alto * .35f}, {px * .5f, -58}, {0, -52}};
    Objetos::forma(g, m, clara, 6, hoja);
  }
  for (int lado = -1; lado <= 1; lado += 2) {
    const float s = float(lado);
    const Objetos::Punto borde[] = {{0, -60}, {s * (w + 1), -67}, {s * (w + 1), -9}, {0, -2}};
    Objetos::forma(g, m, borde, 4, lomo);
    const Objetos::Punto cara[] = {{s * 4, -57}, {s * (w - 2), -63.5f}, {s * (w - 2), -12}, {s * 4, -5.5f}};
    Objetos::forma(g, m, cara, 4, tapa);
  }
  if (ancho > 0.6f) {
    // Una estrella en la tapa y dos renglones en la contratapa.
    Objetos::Punto estrella[10];
    for (int i = 0; i < 10; ++i) {
      const float a = float(i) * float(M_PI) / 5.f - float(M_PI) / 2.f, r = i & 1 ? 5.f : 11.5f;
      estrella[i] = {-w * .5f + r * cosf(a), -35.f + r * sinf(a)};
    }
    Objetos::forma(g, m, estrella, 10, dorado);
    for (int i = 0; i < 2; ++i) {
      const float y = -44.f + 12.f * float(i), fin = i ? w * .62f : w * .78f;
      const Objetos::Punto r[] = {{w * .24f, y + 1.f}, {fin, y - 2.6f}, {fin, y + 1.4f}, {w * .24f, y + 5.f}};
      Objetos::forma(g, m, r, 4, dorado, 0.75f);
    }
  }
  // Las manitos sostienen los costados.
  for (int lado = -1; lado <= 1; lado += 2) {
    const float s = float(lado);
    Objetos::elipse(g, m, s * (w + 1.f), -32, 10.5f, 9.f, contorno);
    Objetos::elipse(g, m, s * (w + 1.f), -32, 8.5f, 7.f, piel);
  }
}
}  // namespace Ocupacion
