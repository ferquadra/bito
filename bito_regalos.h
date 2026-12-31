#pragma once

#include <math.h>
#include <stdint.h>
#include "bito_config.h"
#include "bito_objetos.h"

// Con el botón «+» cae un paquete desde la derecha. Tiembla, le
// salta la tapa y sale una sorpresa. BITO la recibe, dice «¡Gracias!» entre
// líneas de colores y la guarda.
namespace Regalos {
using Objetos::Marco;
using Objetos::Punto;
using Objetos::Tela;
using Azar = uint32_t (*)(uint32_t, uint32_t);

enum Tipo : uint8_t { PEON, CABALLITO, AUTITO, BARQUITO, CORAZON, ESTRELLA,
                      ASTRONAUTA, CARAMELO, NAVE, COHETE, TIPOS };
enum Fase : uint8_t { NADA, CAE, TIEMBLA, ABRE, MUESTRA, GUARDA };
enum Suceso : uint8_t { NINGUNO, TOCA_PISO, SE_ABRE, AGRADECE, GUARDADO };

constexpr uint32_t CAE_MS = 1350, TIEMBLA_MS = 1000, ABRE_MS = 1100, MUESTRA_MS = 4300, GUARDA_MS = 650;
constexpr int COLA = 3;
constexpr float PISO = 208.f;

inline float suave(float t) { return t <= 0.f ? 0.f : t >= 1.f ? 1.f : t * t * (3.f - 2.f * t); }

// Un toque del «+» solo. Con el «-» a la vez es el ajuste de hora, no un regalo.
struct Pulsador {
  bool antes = false, anulado = true;
  uint32_t desde = 0;

  void anular() { anulado = true; }
  bool medir(uint32_t ahora, bool mas, bool menos, bool habilitado) {
    if (!habilitado || menos) anulado = true;
    if (mas && !antes) {
      antes = true;
      desde = ahora;
      return false;
    }
    if (mas) return false;
    // Menos de 25 ms es un rebote del contacto. Más de 2,5 s, algo que lo aprieta.
    const bool vale = antes && !anulado && ahora - desde >= 25 && ahora - desde < 2500;
    antes = false;
    if (!menos) anulado = false;
    return vale;
  }
};

struct Estado {
  Fase fase = NADA;
  Tipo tipo = PEON;
  uint32_t desde = 0;
  uint8_t pedidos = 0;
  uint32_t recibidos = 0;
  uint8_t bolsa[TIPOS] = {}, quedan = 0;
  float piso = 200.f;       // dónde cae, en píxeles de pantalla
  float grande = 1.f;       // en las manos, según el tamaño de BITO

  bool activo() const { return fase != NADA; }
  void pedir() { if (pedidos < COLA) ++pedidos; }
  void olvidar() {
    fase = NADA;
    pedidos = 0;
  }

  // Salen todos antes de repetir, y nunca el mismo dos veces seguidas.
  Tipo siguiente(Azar azar) {
    if (!quedan) {
      for (uint8_t i = 0; i < TIPOS; ++i) bolsa[i] = i;
      quedan = TIPOS;
      for (int i = TIPOS - 1; i > 0; --i) {
        const int j = int(azar(0, uint32_t(i)));
        const uint8_t t = bolsa[i];
        bolsa[i] = bolsa[j];
        bolsa[j] = t;
      }
      if (recibidos && bolsa[TIPOS - 1] == tipo) {
        bolsa[TIPOS - 1] = bolsa[0];
        bolsa[0] = tipo;
      }
    }
    return Tipo(bolsa[--quedan]);
  }
  void empezar(uint32_t ahora, float donde, Azar azar) {
    if (pedidos) --pedidos;
    tipo = siguiente(azar);
    ++recibidos;
    piso = donde;
    fase = CAE;
    desde = ahora;
  }
  Suceso actualizar(uint32_t ahora) {
    static const uint32_t DURA[] = {0, CAE_MS, TIEMBLA_MS, ABRE_MS, MUESTRA_MS, GUARDA_MS};
    if (fase == NADA || ahora - desde < DURA[fase]) return NINGUNO;
    desde = ahora;
    fase = Fase(fase + 1);
    if (fase > GUARDA) {
      fase = NADA;
      return GUARDADO;
    }
    return fase == TIEMBLA ? TOCA_PISO : fase == ABRE ? SE_ABRE : fase == MUESTRA ? AGRADECE : NINGUNO;
  }

  // Centro, giro y tamaño del regalo. "mx, my" es el lugar de las manos.
  void lugar(uint32_t ahora, float mx, float my, float &x, float &y, float &giro, float &talla) const {
    const float t = float(ahora - desde);
    x = piso;
    y = PISO;
    giro = 0.f;
    talla = 1.f;
    if (fase == CAE) {
      // Caída y dos rebotes, cada vez más bajos.
      if (t < 600.f) {
        const float u = t / 600.f;
        y = -30.f + (PISO + 30.f) * u * u;
      } else if (t < 1050.f) {
        const float u = (t - 600.f) / 450.f;
        y = PISO - 44.f * 4.f * u * (1.f - u);
      } else {
        const float u = (t - 1050.f) / 300.f;
        y = PISO - 13.f * 4.f * u * (1.f - (u > 1.f ? 1.f : u));
      }
      x = piso + 16.f * (1.f - suave(t / 1100.f));
      giro = 0.55f * sinf(t * 0.0095f) * (1.f - suave(t / float(CAE_MS)));
    } else if (fase == TIEMBLA) {
      // Cada vez más fuerte: hay algo adentro.
      const float u = t / float(TIEMBLA_MS);
      x = piso + 2.6f * u * sinf(t * 0.055f);
      y = PISO - 3.f * u * fabsf(sinf(t * 0.028f));
      giro = 0.11f * u * sinf(t * 0.043f);
    } else if (fase == ABRE) {
      // La sorpresa sube desde la caja, se frena arriba y va a las manos.
      const float sube = suave(t / 420.f), va = suave((t - 480.f) / 600.f);
      x = piso + (mx - piso) * va;
      y = (PISO + 2.f) - 62.f * sube + (my - (PISO - 60.f)) * va - 14.f * sinf(va * float(M_PI));
      talla = 0.45f + 0.55f * sube;
      giro = 0.35f * sinf(va * 2.f * float(M_PI));
    } else if (fase >= MUESTRA) {
      x = mx;
      y = my;
      if (fase == MUESTRA) {
        talla = 1.f + (grande - 1.f) * suave(t / 250.f);
        giro = 0.10f * sinf(t * 0.006f);
      } else {
        const float u = suave(t / float(GUARDA_MS));
        y += 12.f * u;
        talla = grande * (1.f - u);
      }
    }
  }
};

// ---- Dibujo ----
inline void trazo(Tela &g, const Marco &m, const Punto *p, int n, uint32_t tinta) {
  Objetos::forma(g, m, p, n, Objetos::color(tinta));
}
inline void redondo(Tela &g, const Marco &m, float x, float y, float rx, float ry, uint32_t tinta) {
  Objetos::elipse(g, m, x, y, rx, ry, Objetos::color(tinta));
}

inline void caja(Tela &g, const Marco &m, float opaco = 1.f) {
  const Punto frente[] = {{-18, -9}, {18, -9}, {17, 18}, {-17, 18}};
  const Punto lado[] = {{5, -9}, {18, -9}, {17, 18}, {5, 18}};
  const Punto cinta[] = {{-4, -9}, {4, -9}, {4, 18}, {-4, 18}};
  Objetos::forma(g, m, frente, 4, Objetos::color(0xEE6F73), opaco);
  Objetos::forma(g, m, lado, 4, Objetos::color(0xDB5B62), opaco);
  Objetos::forma(g, m, cinta, 4, Objetos::color(0xFFD25E), opaco);
}
inline void tapa(Tela &g, const Marco &m, float opaco = 1.f) {
  auto lazo = [&](float x, float y, float rx, float ry, uint32_t c) {
    Objetos::elipse(g, m, x, y, rx, ry, Objetos::color(c), opaco);
  };
  lazo(-8, -20, 9, 5.5f, 0xD9A02B);
  lazo(8, -20, 9, 5.5f, 0xD9A02B);
  lazo(-8, -20, 5, 2.4f, 0xFFDF7E);
  lazo(8, -20, 5, 2.4f, 0xFFDF7E);
  const Punto techo[] = {{-21, -16}, {21, -16}, {21, -6}, {-21, -6}};
  const Punto filo[] = {{-21, -8}, {21, -8}, {21, -5.5f}, {-21, -5.5f}};
  const Punto cinta[] = {{-4, -16}, {4, -16}, {4, -5.5f}, {-4, -5.5f}};
  Objetos::forma(g, m, techo, 4, Objetos::color(0xF78C8A), opaco);
  Objetos::forma(g, m, filo, 4, Objetos::color(0xC94C55), opaco);
  Objetos::forma(g, m, cinta, 4, Objetos::color(0xFFD25E), opaco);
  lazo(0, -18, 4.6f, 4, 0xF0B83C);
}

inline void peon(Tela &g, const Marco &m) {
  const Punto base[] = {{-16, 11}, {16, 11}, {18, 19}, {-18, 19}};
  const Punto cuerpo[] = {{-5, -4}, {5, -4}, {6.5f, 4}, {12, 12}, {-12, 12}, {-6.5f, 4}};
  const Punto luz[] = {{1, -4}, {5, -4}, {6.5f, 4}, {12, 12}, {4, 12}};
  trazo(g, m, cuerpo, 6, 0xFFF1D6);
  trazo(g, m, luz, 5, 0xE0C79C);
  trazo(g, m, base, 4, 0xF3DDB3);
  const Punto pie[] = {{-17, 15.5f}, {17, 15.5f}, {18, 19}, {-18, 19}};
  trazo(g, m, pie, 4, 0xC9AA78);
  redondo(g, m, 0, -5, 11, 3.4f, 0xE0C79C);
  redondo(g, m, 0, -13, 9.5f, 9.5f, 0xE0C79C);
  redondo(g, m, -1.2f, -14, 8.2f, 8.2f, 0xFFF1D6);
}

inline void caballito(Tela &g, const Marco &m) {
  // Cuerpo en curva: discos encimados, de la cabeza a la cola enrulada.
  const Punto aleta[] = {{5, -4}, {16, -6}, {17, 3}, {7, 6}};
  trazo(g, m, aleta, 4, 0xFFD36B);
  const Punto cresta[] = {{-6, -17}, {-5, -25}, {0, -20}, {4, -25}, {6, -18}, {11, -19}, {8, -11}};
  trazo(g, m, cresta, 7, 0xF08A3C);
  static const float C[][3] = {{1, -12, 8}, {3, -5, 7.4f}, {4, 1, 8.4f}, {2, 7, 7.2f}, {-1, 12, 5.6f},
                               {-5, 15.5f, 4.4f}, {-9.5f, 15.5f, 3.6f}, {-12, 12, 3.1f}, {-10.5f, 8.6f, 2.6f}, {-7.4f, 9.4f, 2.1f}};
  for (const auto &c : C) redondo(g, m, c[0] + 1.f, c[1] + 1.f, c[2] + 0.6f, c[2] + 0.6f, 0xE27F33);
  for (const auto &c : C) redondo(g, m, c[0] - 0.4f, c[1] - 0.4f, c[2] - 0.6f, c[2] - 0.6f, 0xFFA95A);
  const Punto hocico[] = {{-3, -15}, {-14, -12}, {-15, -7.5f}, {-3, -7}};
  trazo(g, m, hocico, 4, 0xFFA95A);
  redondo(g, m, -14, -9.8f, 2.6f, 3.2f, 0xE27F33);
  for (int i = 0; i < 3; ++i) redondo(g, m, 0.5f - i * 0.5f, -3.f + 5.5f * float(i), 4.2f, 1.1f, 0xFFD9A0);
  redondo(g, m, -1, -13.5f, 2.5f, 2.8f, 0x23323A);
  redondo(g, m, -1.8f, -14.4f, 0.9f, 0.9f, 0xFFFFFF);
}

inline void autito(Tela &g, const Marco &m) {
  const Punto techo[] = {{-13, 1}, {-8, -12}, {7, -12}, {14, 1}};
  const Punto atras[] = {{-9.4f, -1}, {-6, -9}, {-1.4f, -9}, {-1.4f, -1}};
  const Punto frente[] = {{1.4f, -1}, {1.4f, -9}, {5.6f, -9}, {10, -1}};
  const Punto chapa[] = {{-22, 1}, {-20, -2}, {17, -2}, {22, 2}, {23, 12}, {-22, 12}};
  const Punto zocalo[] = {{-22, 7}, {22.6f, 7}, {23, 12}, {-22, 12}};
  trazo(g, m, techo, 4, 0x3E9BDB);
  trazo(g, m, chapa, 6, 0x4FB0EE);
  trazo(g, m, zocalo, 4, 0x2F80BD);
  trazo(g, m, atras, 4, 0xDFF4FF);
  trazo(g, m, frente, 4, 0xDFF4FF);
  redondo(g, m, 20.5f, 3.6f, 2.4f, 2.6f, 0xFFE27A);
  for (int l = -1; l <= 1; l += 2) {
    redondo(g, m, 12.f * float(l), 12, 7, 7, 0x24323B);
    redondo(g, m, 12.f * float(l), 12, 3.2f, 3.2f, 0xDCE5EA);
  }
}

inline void barquito(Tela &g, const Marco &m) {
  const Punto vela[] = {{0, -20}, {14, 5}, {-14, 5}};
  const Punto pliegue[] = {{0, -20}, {14, 5}, {0, 5}};
  const Punto casco[] = {{-24, 0}, {0, 5}, {24, 0}, {14, 17}, {-14, 17}};
  const Punto sombra[] = {{0, 5}, {24, 0}, {14, 17}, {0, 17}};
  trazo(g, m, vela, 3, 0xFFFFFF);
  trazo(g, m, pliegue, 3, 0xCFE0EA);
  trazo(g, m, casco, 5, 0xF6FAFC);
  trazo(g, m, sombra, 4, 0xBBD0DD);
  const Punto raya[] = {{-20.5f, 6}, {0, 10.6f}, {20.5f, 6}, {19, 8.6f}, {0, 13.2f}, {-19, 8.6f}};
  trazo(g, m, raya, 6, 0x6FB7E6);
}

inline void corazon(Tela &g, const Marco &m) {
  Punto p[40], q[40];
  for (int i = 0; i < 40; ++i) {
    const float a = float(i) * float(M_PI) / 20.f, s = sinf(a);
    const float x = 16.f * s * s * s, y = -(13.f * cosf(a) - 5.f * cosf(2 * a) - 2.f * cosf(3 * a) - cosf(4 * a));
    p[i] = {x * 1.26f, y * 1.22f};
    q[i] = {x * 1.06f - 0.8f, y * 1.02f - 0.8f};
  }
  trazo(g, m, p, 40, 0xD9455F);
  trazo(g, m, q, 40, 0xFF6F86);
  redondo(g, m, -9, -7.5f, 4, 3, 0xFFC2CB);
}

inline void estrella(Tela &g, const Marco &m) {
  Punto p[10], q[10];
  for (int i = 0; i < 10; ++i) {
    const float a = float(i) * float(M_PI) / 5.f - float(M_PI) / 2.f, r = i & 1 ? 10.8f : 22.f;
    p[i] = {r * cosf(a), r * sinf(a) + 1.f};
    q[i] = {(r - 3.6f) * cosf(a) - 0.4f, (r - 3.6f) * sinf(a) + 0.6f};
  }
  trazo(g, m, p, 10, 0xE5A424);
  trazo(g, m, q, 10, 0xFFD65C);
  redondo(g, m, -4.5f, -4, 2.6f, 2, 0xFFF3C4);
}

inline void astronauta(Tela &g, const Marco &m) {
  // Mochila, piernas, brazos, cuerpo y casco con visor.
  const Punto mochila[] = {{-13, -5}, {13, -5}, {13, 11}, {-13, 11}};
  trazo(g, m, mochila, 4, 0x8FA3B3);
  for (int l = -1; l <= 1; l += 2) {
    const float s = float(l);
    redondo(g, m, s * 14.f, 1.f, 4.6f, 6.4f, 0xCBD8E2);
    redondo(g, m, s * 15.6f, 6.4f, 3.4f, 3.4f, 0xF2914B);
    redondo(g, m, s * 5.4f, 15.f, 5.2f, 6.f, 0xDCE6ED);
    redondo(g, m, s * 5.8f, 19.4f, 5.6f, 2.8f, 0xF2914B);
  }
  redondo(g, m, 0, 4, 11.4f, 11.f, 0xF4F8FB);
  const Punto panel[] = {{-5.5f, 3}, {5.5f, 3}, {5.5f, 10}, {-5.5f, 10}};
  trazo(g, m, panel, 4, 0xB9C8D4);
  redondo(g, m, -2.6f, 6.4f, 1.7f, 1.7f, 0xE4555F);
  redondo(g, m, 2.6f, 6.4f, 1.7f, 1.7f, 0x4DB56C);
  redondo(g, m, 0, -10, 13.6f, 12.6f, 0xCBD8E2);
  redondo(g, m, 0, -10.6f, 12.4f, 11.4f, 0xFFFFFF);
  redondo(g, m, 0, -9.6f, 9.6f, 7.8f, 0xE5A424);
  redondo(g, m, 0, -9.6f, 8.4f, 6.6f, 0x20435C);
  redondo(g, m, -3.4f, -12, 2.8f, 1.7f, 0x9FD4F2);
}

inline void caramelo(Tela &g, const Marco &m) {
  // Envoltorio retorcido a los costados y rayas en espiral.
  for (int l = -1; l <= 1; l += 2) {
    const float s = float(l);
    const Punto lazo[] = {{s * 10, 0}, {s * 24, -11}, {s * 21, -4}, {s * 25, 0}, {s * 21, 4}, {s * 24, 11}};
    const Punto pliegue[] = {{s * 10, 0}, {s * 21, -4}, {s * 25, 0}, {s * 21, 4}};
    trazo(g, m, lazo, 6, 0xE8549A);
    trazo(g, m, pliegue, 4, 0xFF94C2);
  }
  redondo(g, m, 0, 0, 14.4f, 14.4f, 0xC93B80);
  redondo(g, m, 0, 0, 13, 13, 0xFF7DB4);
  for (int i = 0; i < 4; ++i) {
    // Cada raya es una medialuna que gira alrededor del centro.
    const float a = float(i) * float(M_PI) / 2.f + 0.3f;
    Punto r[9];
    for (int k = 0; k < 5; ++k) {
      const float d = 13.f * float(k) / 4.f, g1 = a + 0.075f * d, g2 = g1 + 0.62f;
      r[k] = {d * cosf(g1), d * sinf(g1)};
      if (k) r[9 - k] = {d * cosf(g2), d * sinf(g2)};
    }
    trazo(g, m, r, 9, 0xFFF3F8);
  }
  redondo(g, m, -5, -7, 3.2f, 2.1f, 0xFFFFFF);
}

inline void nave(Tela &g, const Marco &m) {
  // Plato volador con cúpula y un pasajero verde.
  const Punto luz[] = {{-8, 7}, {8, 7}, {15, 22}, {-15, 22}};
  Objetos::forma(g, m, luz, 4, Objetos::color(0xC9F27B), 0.55f);
  redondo(g, m, 0, -6, 12.6f, 13, 0x5FAFD0);
  redondo(g, m, 0, -6, 11, 11.4f, 0xBFEAF7);
  redondo(g, m, 0, -5, 6.4f, 7, 0x6CC24A);
  redondo(g, m, -2.6f, -6, 1.9f, 2.7f, 0x1D2B22);
  redondo(g, m, 2.6f, -6, 1.9f, 2.7f, 0x1D2B22);
  redondo(g, m, -5.4f, -13, 2.6f, 1.6f, 0xFFFFFF);
  redondo(g, m, 0, 5, 24, 8.6f, 0x6A4FB0);
  redondo(g, m, 0, 3, 23, 6.8f, 0x9A7FE0);
  redondo(g, m, 0, 1, 14, 3, 0xBBA6F2);
  static const uint32_t LUCES[4] = {0xFFD95C, 0xFF7B7B, 0x7BE08A, 0xFFD95C};
  for (int i = 0; i < 4; ++i) redondo(g, m, -15.f + 10.f * float(i), i == 0 || i == 3 ? 5.6f : 7.8f, 2.4f, 2.2f, LUCES[i]);
}

inline void cohete(Tela &g, const Marco &m) {
  const Punto fuego[] = {{-6, 12}, {6, 12}, {3.4f, 19}, {0, 26}, {-3.4f, 19}};
  const Punto llama[] = {{-3, 12}, {3, 12}, {0, 20}};
  trazo(g, m, fuego, 5, 0xFF9A3C);
  trazo(g, m, llama, 3, 0xFFE27A);
  const Punto alaI[] = {{-7, 0}, {-15, 9}, {-15, 16}, {-7, 11}}, alaD[] = {{7, 0}, {15, 9}, {15, 16}, {7, 11}};
  trazo(g, m, alaI, 4, 0xE4555F);
  trazo(g, m, alaD, 4, 0xC2404C);
  const Punto cuerpo[] = {{0, -25}, {4.5f, -19}, {7.6f, -11}, {8.4f, -2}, {7, 13}, {-7, 13}, {-8.4f, -2}, {-7.6f, -11}, {-4.5f, -19}};
  const Punto lado[] = {{0, -25}, {4.5f, -19}, {7.6f, -11}, {8.4f, -2}, {7, 13}, {2.6f, 13}, {3.4f, -4}};
  trazo(g, m, cuerpo, 9, 0xF6FAFC);
  trazo(g, m, lado, 7, 0xC6D3DD);
  const Punto punta[] = {{0, -25}, {4.5f, -19}, {6.4f, -14.5f}, {-6.4f, -14.5f}, {-4.5f, -19}};
  trazo(g, m, punta, 5, 0xE4555F);
  redondo(g, m, 0, -5.5f, 5, 5, 0x3C5A6E);
  redondo(g, m, 0, -5.5f, 3.6f, 3.6f, 0x7FCBF0);
  redondo(g, m, -1.2f, -6.8f, 1.2f, 1, 0xFFFFFF);
  const Punto franja[] = {{-7.6f, 6}, {7.6f, 6}, {7.3f, 9}, {-7.3f, 9}};
  trazo(g, m, franja, 4, 0x3E7FC0);
  const Punto aleta[] = {{-1.6f, 6}, {1.6f, 6}, {1.6f, 17}, {-1.6f, 17}};
  trazo(g, m, aleta, 4, 0xE4555F);
}

inline void icono(Tela &g, Tipo t, float x, float y, float giro, float talla) {
  if (talla <= 0.05f) return;
  const Marco m(x, y, giro, talla, talla);
  if (t == PEON) peon(g, m);
  else if (t == CABALLITO) caballito(g, m);
  else if (t == AUTITO) autito(g, m);
  else if (t == BARQUITO) barquito(g, m);
  else if (t == CORAZON) corazon(g, m);
  else if (t == ESTRELLA) estrella(g, m);
  else if (t == ASTRONAUTA) astronauta(g, m);
  else if (t == CARAMELO) caramelo(g, m);
  else if (t == NAVE) nave(g, m);
  else if (t == COHETE) cohete(g, m);
}

// Sombra difusa con la forma del regalo, para separarlo de la panza clara. La
// silueta se calcula una vez por regalo.
struct Silueta {
  static constexpr int LADO = 60, PASO = 2;  // a media resolución alcanza: es difusa
  static constexpr int N = LADO / PASO;
  uint8_t alfa[N][N] = {};
  int clave = -1;

  void preparar(Tipo t, float talla) {
    const int nueva = int(t) * 1000 + int(talla * 100.f);
    if (nueva == clave) return;
    clave = nueva;
    static uint16_t dibujo[N * N];
    static uint8_t otra[N][N];
    for (auto &p : dibujo) p = 0x0821;  // un tono que ningún regalo usa
    Tela g{dibujo, N, N, 0};
    icono(g, t, float(N) / 2.f, float(N) / 2.f, 0.f, talla / float(PASO));
    for (int y = 0; y < N; ++y) for (int x = 0; x < N; ++x) alfa[y][x] = dibujo[y * N + x] == 0x0821 ? 0 : 60;
    // Dos pasadas de promedio la ablandan.
    for (int vuelta = 0; vuelta < 2; ++vuelta) {
      for (int y = 0; y < N; ++y) for (int x = 0; x < N; ++x) {
        int suma = 0;
        for (int j = -1; j <= 1; ++j) for (int i = -1; i <= 1; ++i)
          if (y + j >= 0 && y + j < N && x + i >= 0 && x + i < N) suma += alfa[y + j][x + i];
        otra[y][x] = uint8_t(suma / 9);
      }
      for (int y = 0; y < N; ++y) for (int x = 0; x < N; ++x) alfa[y][x] = otra[y][x];
    }
  }
  void mostrar(Tela &g, float x, float y, float fuerza) const {
    const uint16_t tinta = Objetos::color(0x2A2140);
    const int x0 = int(x) - LADO / 2 + 3, y0 = int(y) - LADO / 2 + 4, k = int(fuerza * 64.f);
    for (int j = 0; j < LADO; ++j) {
      const int fila = y0 + j - g.origenY;
      if (fila < 0 || fila >= g.alto) continue;
      uint16_t *l = g.pixeles + fila * g.ancho;
      for (int i = 0; i < LADO; ++i) {
        const int px = x0 + i;
        if (px < 0 || px >= g.ancho) continue;
        // Entre celdas, el promedio de las vecinas evita los escalones.
        const int a = j / PASO, b = i / PASO, a2 = (j + 1) / PASO, b2 = (i + 1) / PASO;
        const int s = alfa[a][b] + alfa[a2 < N ? a2 : a][b] + alfa[a][b2 < N ? b2 : b] +
                      alfa[a2 < N ? a2 : a][b2 < N ? b2 : b];
        if (s > 3) l[px] = Objetos::mezcla(l[px], tinta, s * k / 256);
      }
    }
  }
};

// Líneas de colores que salen de atrás de BITO. Se mueven, no destellan.
inline void lineas(Tela &g, const Estado &e, uint32_t ahora, float cx, float cy) {
  if (e.fase != MUESTRA && e.fase != GUARDA) return;
  static const uint32_t TINTAS[7] = {0xFF6B6B, 0xFFA24C, 0xFFD95C, 0x7BDB7F, 0x5CC8F2, 0x8C8CF5, 0xF27BC8};
  const float t = e.fase == MUESTRA ? float(ahora - e.desde) : float(MUESTRA_MS) + float(ahora - e.desde);
  const float total = float(MUESTRA_MS + GUARDA_MS);
  constexpr int RAYOS = 28;
  for (int i = 0; i < RAYOS; ++i) {
    // Cada una con su ritmo. Las de la primera tanda salen todas juntas.
    const float ciclo = 1150.f + float(i * 47 % 260), atraso = float(i & 1) * 540.f + float(i * 89 % 230);
    const float tt = t - atraso;
    if (tt < 0.f) continue;
    const float n = floorf(tt / ciclo), u = (tt - n * ciclo) / ciclo;
    if (tt - u * ciclo > total - 1100.f) continue;  // al final no salen nuevas
    const float a = (float(i) + 0.31f * n) * 2.f * float(M_PI) / float(RAYOS);
    const float cabeza = 48.f + 165.f * (1.f - (1.f - u) * (1.f - u));
    const float largo = 60.f * sinf(u * float(M_PI) * 0.9f + 0.25f);
    const float c = cosf(a), s = sinf(a), cola = cabeza - largo > 40.f ? cabeza - largo : 40.f;
    Objetos::linea(g, {cx + c * cola, cy + s * cola}, {cx + c * cabeza, cy + s * cabeza},
                   3.6f + 4.2f * u, Objetos::color(TINTAS[(i + int(n) * 3) % 7]), 1.f - suave((u - 0.62f) / 0.38f));
  }
}

// El regalo, delante de BITO, y las chispas cuando lo guarda.
inline void dibujar(Tela &g, const Estado &e, uint32_t ahora, float mx, float my, uint16_t sombra,
                    Silueta *silueta = nullptr) {
  if (!e.activo()) return;
  float x, y, giro, talla;
  e.lugar(ahora, mx, my, x, y, giro, talla);
  const float t = float(ahora - e.desde);
  if (e.fase <= TIEMBLA) {
    const float cerca = 1.f - (PISO - y) / 240.f;
    Objetos::elipse(g, Marco(x, 229.f), 0, 0, 19.f * cerca, 3.6f * cerca, sombra);
    const Marco m(x, y, giro, talla, talla);
    caja(g, m);
    tapa(g, m);
    return;
  }
  if (e.fase == ABRE) {
    // La sorpresa asoma por detrás del frente de la caja. La tapa sale volando.
    const float seVa = 1.f - suave((t - 700.f) / 380.f), vuela = t / 620.f;
    Objetos::elipse(g, Marco(e.piso, 229.f), 0, 0, 19.f * seVa, 3.6f * seVa, sombra);
    const bool adentro = t < 330.f;
    if (adentro) icono(g, e.tipo, x, y, giro, talla);
    if (seVa > 0.03f) caja(g, Marco(e.piso, PISO + 18.f * (1.f - seVa), 0.f, 1.f + 0.05f * sinf(t * 0.02f) * seVa, seVa));
    if (vuela < 1.f)
      tapa(g, Marco(e.piso + 30.f * vuela, PISO - 92.f * vuela * (1.65f - vuela), 2.4f * vuela),
           1.f - suave((vuela - 0.6f) / 0.4f));
    if (silueta && t > 640.f) {
      silueta->preparar(e.tipo, e.grande);
      silueta->mostrar(g, x, y, 0.75f * suave((t - 640.f) / 400.f));
    }
    if (!adentro) icono(g, e.tipo, x, y, giro, talla);
    return;
  }
  if (silueta) {
    silueta->preparar(e.tipo, e.grande);
    silueta->mostrar(g, x, y, e.fase == GUARDA ? 0.75f * (1.f - suave(t / 300.f)) : 0.75f);
  }
  icono(g, e.tipo, x, y, giro, talla);
  if (e.fase == GUARDA) {
    const float u = float(ahora - e.desde) / float(GUARDA_MS);
    const uint16_t oro = Objetos::color(0xFFE58A);
    for (int i = 0; i < 6; ++i) {
      const float a = float(i) * float(M_PI) / 3.f + 0.4f, r = 10.f + 30.f * suave(u);
      const Marco m(mx + r * cosf(a), my + r * sinf(a));
      Objetos::elipse(g, m, 0, 0, 2.8f * (1.f - u), 2.8f * (1.f - u), oro);
    }
  }
}
}  // namespace Regalos
