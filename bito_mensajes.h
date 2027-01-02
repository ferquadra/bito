#pragma once

#include <string.h>
#include "bito_config.h"
#include "bito_fuente.h"
#include "bito_tipos.h"
#include "bito_incubacion.h"

enum TipoFrase { ESPONTANEA, AFECTIVA };
enum IntencionFrase { COMENTARIO, PEDIDO, AVISO };
enum ContextoFrase { CUALQUIERA, SOLO_ALEGRE, SOLO_CON_SUENO, SOLO_BATERIA, SOLO_HAMBRE,
                     SOLO_CANCION };
enum Vocabulario { GENERAL, SALUDO, PRIMERAS, INFANTIL, MAYOR };

struct Frase {
  const char *texto;
  TipoFrase tipo;
  ContextoFrase contexto;
  Vocabulario vocabulario;
  IntencionFrase intencion;
  constexpr Frase(const char *t, TipoFrase tipo, ContextoFrase contexto, Vocabulario vocab = GENERAL,
                  IntencionFrase intencion = COMENTARIO)
      : texto(t), tipo(tipo), contexto(contexto), vocabulario(vocab), intencion(intencion) {}
};

constexpr Frase FRASE_ENERGIA{"¡Ya tengo energía!", AFECTIVA, CUALQUIERA, GENERAL, AVISO};

constexpr Frase FRASE_OCUPADO{"¡Ocupado!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_YA_VOY{"¡Ya voy!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_MANOS{"¡Me lavé las manos!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};

constexpr Frase FRASES_TORMENTA[] = {
  {"¡Qué tormentita!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO},
  {"¡Qué fea tormenta!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO},
  {"¡Me estoy mojando!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO},
  {"¡Basta de lluvia!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO},
  {"¿Cuándo para?", ESPONTANEA, CUALQUIERA, GENERAL, AVISO},
};
constexpr int TORMENTAS = sizeof(FRASES_TORMENTA) / sizeof(FRASES_TORMENTA[0]);
constexpr Frase FRASE_FEA{"¡Qué tormenta fea!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_GRACIAS{"¡Gracias!", AFECTIVA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_CUENTO{"¡Qué lindo cuento!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_RECARGA{"Necesito recargarme", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_SIESTA{"Me hago una siestita", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_VOLVISTE{"¡Volviste!", AFECTIVA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_UNA{"¡Otra vez!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_DOS{"¡Muy bien!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_TRES{"¡Genial!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_LINDA{"¡Qué linda!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_HAMBRE{"Tengo hambre", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};
constexpr Frase FRASE_FRUTA{"¡Qué rica fruta!", ESPONTANEA, CUALQUIERA, GENERAL, AVISO};

constexpr Frase FRASES[] = {
  {"Necesito recargarme", ESPONTANEA, SOLO_BATERIA, GENERAL, AVISO},
  {"Tengo sueñito", ESPONTANEA, SOLO_CON_SUENO, GENERAL, AVISO},
  {"Tengo hambrita", ESPONTANEA, SOLO_HAMBRE, GENERAL, AVISO},
  {"Canté una canción", ESPONTANEA, SOLO_CANCION},
  {"¡Hola!", ESPONTANEA, CUALQUIERA, SALUDO},
  {"¡Mimos!", AFECTIVA, CUALQUIERA, PRIMERAS, PEDIDO},
  {"¡Upa!", AFECTIVA, CUALQUIERA, PRIMERAS, PEDIDO},
  {"¡Otra vez!", ESPONTANEA, CUALQUIERA, PRIMERAS, PEDIDO},
  {"¡Mirá!", ESPONTANEA, CUALQUIERA, PRIMERAS},
  {"¡Un beso!", AFECTIVA, CUALQUIERA, PRIMERAS, PEDIDO},
  {"Estoy contento", ESPONTANEA, SOLO_ALEGRE, PRIMERAS},
  {"Qué lindo estar acá", ESPONTANEA, CUALQUIERA, PRIMERAS},
  {"¡Qué lindo día!", ESPONTANEA, SOLO_ALEGRE, PRIMERAS},
  {"¡Ya sé saltar!", ESPONTANEA, SOLO_ALEGRE, INFANTIL},
  {"¿Me das la mano?", AFECTIVA, CUALQUIERA, INFANTIL, PEDIDO},
  {"Lo lindo lleva tiempo", ESPONTANEA, CUALQUIERA, MAYOR},
  {"Hoy aprendí algo", ESPONTANEA, CUALQUIERA, MAYOR},
  {"Qué bien hace reír", AFECTIVA, SOLO_ALEGRE, MAYOR},
  {"¿Qué hacés?", ESPONTANEA, CUALQUIERA, GENERAL, PEDIDO},
  {"Estoy pensando…", ESPONTANEA, CUALQUIERA},
  {"¡Mirá mis hojitas!", ESPONTANEA, SOLO_ALEGRE},
  {"Tengo una idea…", ESPONTANEA, CUALQUIERA},
  {"¡Acá estoy!", ESPONTANEA, CUALQUIERA, INFANTIL},
  {"¿Jugamos?", ESPONTANEA, SOLO_ALEGRE, GENERAL, PEDIDO},
  {"¡Qué divertido!", ESPONTANEA, SOLO_ALEGRE},
  {"¡Me gusta cantar!", ESPONTANEA, SOLO_ALEGRE},
  {"Hoy estoy curioso.", ESPONTANEA, SOLO_ALEGRE},
  {"¡Qué tranquilidad!", ESPONTANEA, SOLO_ALEGRE},
  {"¡Estoy feliz!", ESPONTANEA, SOLO_ALEGRE},
  {"¿Qué habrá allá?", ESPONTANEA, CUALQUIERA},
  {"¡Tengo cosquillas!", ESPONTANEA, SOLO_ALEGRE},

  {"¡Te quiero!", AFECTIVA, CUALQUIERA},
  {"Me gusta verte.", AFECTIVA, CUALQUIERA},
  {"¡Qué lindo verte!", AFECTIVA, CUALQUIERA},
  {"¿Me hacés mimos?", AFECTIVA, CUALQUIERA, GENERAL, PEDIDO},
  {"¡Un abracito!", AFECTIVA, CUALQUIERA, INFANTIL, PEDIDO},
  {"Me gusta estar acá.", AFECTIVA, CUALQUIERA},
  {"Sos mi amigo.", AFECTIVA, CUALQUIERA},
  {"¡Gracias!", AFECTIVA, CUALQUIERA},
  {"¡Qué bien se siente!", AFECTIVA, SOLO_ALEGRE},
  {"Me hacés feliz.", AFECTIVA, SOLO_ALEGRE},
  {"¡Qué lindos mimos!", AFECTIVA, SOLO_ALEGRE},
  {"¡Te quiero mucho!", AFECTIVA, CUALQUIERA},
};

inline bool esPedido(const Frase &frase) { return frase.intencion == PEDIDO; }

// Medir la tinta visible, no la cantidad de bytes UTF-8. Se hace una sola
// vez por frase, guardando los glifos para reutilizarlos en cada cuadro.
struct LineaMensaje {
  const GlifoBito *letras[40];
  int cantidad = 0;
  int x = 0, base = 0;

  bool preparar(const char *texto, int ancho = BITO_CARTEL_ANCHO, int centro = BITO_CENTER_X) {
    cantidad = 0;
    int cursor = 0, izq = 0, der = 0, arriba = 0, abajo = 0;
    while (*texto) {
      const GlifoBito *letra = nullptr;
      for (const auto &g : GLIFOS_BITO) {
        if (g.utf8[0] == *texto && strncmp(texto, g.utf8, strlen(g.utf8)) == 0) {
          letra = &g;
          break;
        }
      }
      if (!letra || cantidad == 40) return false;
      letras[cantidad++] = letra;
      const int inicio = cursor + letra->x;
      if (letra->ancho) {
        if (!der || inicio < izq) izq = inicio;
        if (inicio + letra->ancho > der) der = inicio + letra->ancho;
        if (letra->y < arriba) arriba = letra->y;
        if (letra->y + letra->alto > abajo) abajo = letra->y + letra->alto;
      }
      cursor += letra->avance;
      texto += strlen(letra->utf8);
    }
    if (!der || der - izq > ancho - 2 * BITO_CARTEL_MARGEN ||
        abajo - arriba > BITO_CARTEL_ALTO - 6) return false;
    x = centro - (der - izq) / 2 - izq;
    base = (BITO_CARTEL_ALTO - (abajo - arriba)) / 2 - arriba;
    return true;
  }
};

struct Mensajes {
  using Azar = uint32_t (*)(uint32_t, uint32_t);
  const Frase *actual = nullptr;
  LineaMensaje linea;
  uint32_t desde = 0, espera = 0, dura = BITO_MENSAJE_MS;
  uint32_t pausaMin = BITO_MENSAJE_MIN_MS, pausaMax = BITO_MENSAJE_MAX_MS;

  void programar(uint32_t ahora, Azar azar) {
    actual = nullptr;
    desde = ahora;
    espera = azar(pausaMin, pausaMax);
  }

  void fijarPausa(uint32_t minimo, uint32_t maximo) {
    pausaMin = minimo;
    pausaMax = maximo;
  }

  void ocultar(uint32_t ahora, Azar azar) {
    if (actual) programar(ahora, azar);
  }

  bool cabe(const char *texto, bool cinta) const {
    LineaMensaje prueba;
    if (!cinta) return prueba.preparar(texto);
    return prueba.preparar(texto, BITO_CARTEL_CINTA_ANCHO,
                           BITO_CARTEL_CINTA_X + BITO_CARTEL_CINTA_ANCHO / 2);
  }

  bool acomodar(bool cinta) {
    if (!actual) return true;
    if (cabe(actual->texto, cinta) &&
        linea.preparar(actual->texto,
                       cinta ? BITO_CARTEL_CINTA_ANCHO : BITO_CARTEL_ANCHO,
                       cinta ? BITO_CARTEL_CINTA_X + BITO_CARTEL_CINTA_ANCHO / 2 : BITO_CENTER_X))
      return true;
    return linea.preparar(actual->texto);
  }

  bool pedirExacta(const Frase &frase, uint32_t ahora, bool cinta, uint32_t tiempo = BITO_MENSAJE_MS) {
    if (!acomodarFrase(frase, cinta)) return false;
    actual = &frase;
    desde = ahora;
    dura = tiempo;
    return true;
  }

  void actualizar(uint32_t ahora, Emocion emocion, bool ocupado, Azar azar,
                  bool conSueno = false, bool bateriaBaja = false,
                  uint8_t etapa = Vida::JUVENTUD, uint64_t edadEtapa = 0,
                  bool conHambre = false, bool recienCanto = false,
                  bool permitirPedido = true) {
    if (actual) {
      if (ahora - desde >= dura) programar(ahora, azar);
      return;
    }
    if (ocupado || ahora - desde < espera) return;

    const bool alegre = emocion == CONTENTO || emocion == MUY_CONTENTO;
    const Frase *opciones[sizeof(FRASES) / sizeof(FRASES[0])];
    int n = 0;
    for (const auto &frase : FRASES) {
      if (!alegre && frase.contexto == SOLO_ALEGRE) continue;
      if (!permitirPedido && frase.intencion == PEDIDO) continue;
      if (&frase == ultimas[0] || &frase == ultimas[1] || &frase == ultimas[2]) continue;
      if (frase.contexto == SOLO_CON_SUENO || frase.contexto == SOLO_BATERIA ||
          frase.contexto == SOLO_HAMBRE) {
        if (frase.contexto == SOLO_BATERIA ? !bateriaBaja :
            frase.contexto == SOLO_HAMBRE ? !conHambre : !conSueno) continue;
        opciones[0] = &frase;
        n = 1;
        break;
      }
      if (frase.contexto == SOLO_CANCION) {
        if (!recienCanto) continue;
      } else if (etapa == Vida::NINEZ) {
        if (frase.vocabulario != SALUDO && frase.vocabulario != PRIMERAS &&
            !(frase.vocabulario == INFANTIL && edadEtapa >= Vida::NINEZ_MS / 3)) continue;
      } else {
        if (frase.vocabulario == MAYOR && etapa != Vida::VEJEZ) continue;
        if (frase.vocabulario == PRIMERAS) continue;
      }
      opciones[n++] = &frase;
    }
    // Si una frase nueva no entra, elegir otra sin recortar.
    while (n) {
      const int i = azar(0, n - 1);
      const Frase *elegida = opciones[i];
      opciones[i] = opciones[--n];
      if (!linea.preparar(elegida->texto)) continue;
      actual = elegida;
      desde = ahora;
      dura = BITO_MENSAJE_MS;
      ultimas[2] = ultimas[1];
      ultimas[1] = ultimas[0];
      ultimas[0] = actual;
      return;
    }
    programar(ahora, azar);
  }

 private:
  bool acomodarFrase(const Frase &frase, bool cinta) {
    if (cabe(frase.texto, cinta) &&
        linea.preparar(frase.texto,
                       cinta ? BITO_CARTEL_CINTA_ANCHO : BITO_CARTEL_ANCHO,
                       cinta ? BITO_CARTEL_CINTA_X + BITO_CARTEL_CINTA_ANCHO / 2 : BITO_CENTER_X))
      return true;
    return linea.preparar(frase.texto);
  }

  const Frase *ultimas[3] = {};
};
