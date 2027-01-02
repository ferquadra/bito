// BITO 1.11.0 · mascota virtual | Waveshare ESP32-C6-Touch-LCD-1.54
// Vida autónoma, interacción táctil, mensajes y canto local.
// Hall permanece intacto en ~/ESP32/Hall/. Sin red, captura ni microSD.

#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <math.h>
#include <sys/time.h>
#include <esp_attr.h>
#include <esp_system.h>
#include "bito_arranque.h"
#include "bito_identidad.h"
#include "bito_partitura.h"
#include "bito_cascaron.h"
#include "bito_crecimiento.h"
#include "bito_reloj.h"
#include "bito_descanso.h"
#include "bito_bengala.h"
#include "bito_suspension.h"
#include "bito_energia.h"
#include "bito_animo.h"
#include "bito_tipos.h"
#include "bito_config.h"
#include "bito_toque.h"
#include "bito_mensajes.h"
#include "bito_audio.h"
#include "bito_merienda.h"
#include "bito_brillo.h"
#include "bito_tormenta.h"
#include "bito_ocupacion.h"
#include "bito_versos.h"
#include "bito_regalos.h"
#include "bito_menu.h"
#include "bito_preguntar.h"
#include "bito_diario.h"
#include "bito_movimiento.h"
#include "bito_paseo.h"
#include "bito_recuerdos.h"
#include "bito_carga.h"
#include "bito_cinta.h"
#include "bito_compania.h"
#include "bito_juegos.h"
#include "bito_objetos.h"
#include "bito_plantas.h"
#include "bito_inventiva.h"
#include "bito_bano.h"
#include "bito_momentos.h"

// Arduino declara todas las funciones antes de la primera. Dos reciben Lienzo.
class Lienzo;

constexpr int CLK_LCD = 1, MOSI_LCD = 2, DC_LCD = 3, RST_LCD = 4;
constexpr int LUZ = 6, CS_LCD = 11, CS_SD = 17;
constexpr int BOTON_MAS = 18, BOTON_MENOS = 9;
RTC_DATA_ATTR HoraLocal reloj = {};
EditorHora editor;
Descanso descanso;
bool consumirContacto = false;
bool validarDespertar = false;
bool refrescoCompleto = false;
int segundosLocales = -1;
bool sonidoPermitido = false;
Vida::Secuencia nacimiento;
Vida::Crecimiento crecimiento;
uint64_t ultimoMimo = 0;
bool frutaBloqueada = false;
Bano::Estado bano;
LineaMensaje cartelBano;
Inventiva::Taller taller;
int estiloTaller = -1;
Momentos::Estado momento;
Tormenta::Estado tormenta;
Ocupacion::Estado ocupacion;
Regalos::Estado regalo;
Regalos::Pulsador pulsador, pulsaMenos;
Regalos::Silueta siluetaRegalo;
Menu::Estado menu;
Menu::Evento pedido = Menu::NADA;
Preguntar::Estado preguntar;
char textoPregunta[48] = "";
const Frase frasePregunta{textoPregunta, AFECTIVA, CUALQUIERA, GENERAL, AVISO};
Menu::Evento ultimaDespedida = Menu::NADA;
uint8_t preguntaVista = 0;
int valorPregunta = 0;
const char *unidadPregunta = nullptr;
float humorEnojo = 0.f, humorTriste = 0.f, humorLlanto = 0.f;
uint32_t consoladoHasta = 0, quejaHambre = 0;
Nave::Estado nave;
Bengala::Estado bengala;
float ladoNave = 0.f;      // 1: chico y abajo, con el cielo libre
float ladoPregunta = 0.f;  // 0 al centro, 1 a la izquierda y más chico
uint32_t cuadrosPorSegundo = 0, cuadrosMarca = 0, cuadrosDesde = 0;
bool juegoPedido = false, siestaPedida = false;
uint32_t pedidoDesde = 0;
uint32_t cantidadLibros = 0, cantidadVersos = 0;
Versos::Inventor versos;
const Frase fraseVerso{versos.texto, ESPONTANEA, CUALQUIERA, GENERAL, AVISO};
Tormenta::Copia copiaNubes;
uint32_t proximaQueja = 0;
uint8_t queja = 0;
uint32_t cantidadTormentas = 0;
bool cancionPendiente = false;  // la inspiró una caricia
uint32_t cancionEn = 0, cantoCompletoEn = 0;
float corrimiento = 0.f;
PuntoToque inicioPantalla{};
Paseo::Estado paseo;
Quietud quietud;
Brillo brillo;
int nivelLuz = 0;
bool luzConPwm = false;
bool saludoPendiente = false;  // «¡Volviste!» después de la siesta
Cinta::Vista cinta;
uint32_t celebraCargaHasta = 0;
bool cartelConCinta = false;
bool mostrarCinta = false;

int64_t sistemaMs() {
  timeval tv{};
  if (gettimeofday(&tv, nullptr) != 0) return -1;
  return int64_t(tv.tv_sec) * 1000 + tv.tv_usec / 1000;
}
constexpr int SDA_I2C = 8, SCL_I2C = 7, INT_TOUCH = 5;

constexpr uint8_t CST816_ADDR = 0x15;
constexpr uint8_t CST816_REG_DATOS = 0x01;
constexpr uint8_t CST816_REG_CHIP_ID = 0xA7;
constexpr uint8_t CST816_REG_SIN_REPOSO = 0xFE;
constexpr uint8_t CST816_REG_MOVIMIENTO = 0xEC;
constexpr uint8_t CST816_REG_IRQ = 0xFA;
constexpr uint8_t CST816_REG_AUTORESET = 0xFB;
constexpr int TOQUE_SOLTAR_MUESTRAS = 3;

constexpr int PANTALLA = BITO_LCD_MAX + 1;
constexpr int FRANJA_ALTO = 40;
static_assert(BITO_CARTEL_Y + BITO_CARTEL_ALTO + BITO_CARTEL_COLA <= FRANJA_ALTO,
              "El cartel debe entrar en la franja superior");
constexpr uint32_t TRANSICION_MS = 420;
constexpr uint32_t CUADRO_MS = 40;
constexpr uint32_t DEMO_MS = 4000;

Adafruit_ST7789 lcd(&SPI, CS_LCD, DC_LCD, RST_LCD);

static uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
  return uint16_t(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

const uint16_t C_FONDO = rgb565(0x10, 0x29, 0x36);
const uint16_t C_SOMBRA = rgb565(0x06, 0x14, 0x1D);
uint16_t C_CUERPO, C_CONTORNO, C_PANZA, C_MEJILLA;
static uint16_t colorPiel(uint32_t rgb) {
  return rgb565(rgb >> 16, (rgb >> 8) & 255, rgb & 255);
}
uint16_t C_HOJA = rgb565(0xB5, 0xE9, 0x66);
uint16_t C_HOJA2 = rgb565(0x95, 0xD7, 0x4E);
const uint16_t C_CARA = rgb565(0x16, 0x34, 0x44);
const uint16_t C_BOCA = rgb565(0x48, 0x2E, 0x43);
const uint16_t C_LENGUA = rgb565(0xFF, 0x83, 0x93);
const uint16_t C_LAGRIMA = rgb565(0x1A, 0xA8, 0xFF);
const uint16_t C_LAGRIMA_BORDE = rgb565(0x06, 0x4E, 0x86);
const uint16_t C_BLANCO = rgb565(0xFF, 0xFF, 0xFF);
// Crema, dos tonos de suavizado de la letra y azul oscuro.
const uint16_t C_CARTEL[] = {rgb565(255, 251, 233), rgb565(178, 196, 191),
                             rgb565(101, 140, 149), rgb565(24, 85, 107)};

static inline float bitoX(float localX, float dx) {
  return float(BITO_CENTER_X) + (localX - 120.f) + dx;
}
static inline float bitoY(float localY, float dy) {
  return localY + float(BITO_SHIFT_Y) + dy;
}

class Lienzo : public GFXcanvas16 {
 public:
  int16_t origenY;
  int escala = 100;
  int corre = 0;  // BITO se aparta para dejarle lugar a la planta
  int correVisible = 0;
  int alza = 0;   // la luz de la nave lo levanta
  Lienzo(uint16_t w, uint16_t h) : GFXcanvas16(w, h), origenY(0) {}

  // Escalar solo al personaje, con los pies en el mismo suelo. El cartel,
  // el reloj y el cascarón mantienen la resolución original.
  int16_t px(int x) const { return corre + (escala == 100 ? x : BITO_CENTER_X + (x - BITO_CENTER_X) * escala / 100); }
  int16_t py(int y) const { return (escala == 100 ? y : BITO_SOMBRA_Y + (y - BITO_SOMBRA_Y) * escala / 100) - alza; }
  void drawPixel(int16_t x, int16_t y, uint16_t color) override {
    GFXcanvas16::drawPixel(px(x), py(y) - origenY, color);
  }
  void drawFastVLine(int16_t x, int16_t y, int16_t h, uint16_t color) override {
    GFXcanvas16::drawFastVLine(px(x), py(y) - origenY, py(y + h - 1) - py(y) + 1, color);
  }
  void drawFastHLine(int16_t x, int16_t y, int16_t w, uint16_t color) override {
    GFXcanvas16::drawFastHLine(px(x), py(y) - origenY, px(x + w - 1) - px(x) + 1, color);
  }
};

Lienzo *lienzo = nullptr;
bool lienzoCompleto = false;
bool lienzoListo = false;
bool touchListo = false;
bool modoDemo = false;

uint8_t toqueSoltarCuenta = 0;
bool toqueAbajoAntes = false;
uint32_t ultimaLecturaToque = 0;

Emocion emocion = CONTENTO;
Animo animo;
bool ensayoPensativo = false;
float juegoHoja = 0.f;
Emocion emocionDesde = CONTENTO;
Pose poseDesde;
Pose poseVisible;
bool enTransicion = false;
uint32_t transicionDesde = 0;
EstiloOjo estiloDesde = OJO_OVAL;
EstiloOjo estiloHacia = OJO_OVAL;

uint32_t ultimoCuadro = 0;
uint32_t cuadros = 0, intervaloMaximo = 0;
uint32_t cantidadCarteles = 0, cantidadCantosAutonomos = 0;
uint32_t cantidadInventadas = 0;
uint32_t cantidadTrinos = 0, cantidadCanciones = 0, cantidadSonidoCartel = 0;
uint32_t cantidadHambre = 0, cantidadGestos = 0, cantidadMaceta = 0, cantidadPedidos = 0;
Compania::Estado compania;
Juegos::Estado juego;
Juegos::Pose poseJuego;
bool juegoPendienteToque = false;
Compania::Modo modoAnterior = Compania::INDEPENDIENTE;
uint32_t proximoParpadeo = 0;
uint32_t parpadeoDesde = 0;
uint32_t parpadeoDuracion = 140;
bool parpadeando = false;
bool dobleParpadeo = false;
uint8_t parpadeosHechos = 0;
uint32_t proximoDemo = 0;

uint32_t respiroDesde = 0;
uint32_t cicloRespiroMs = 3000;
float respiroAmp = 2.4f;

Curiosidad curiosidad = CUR_NADA;
uint32_t curiosidadDesde = 0;
uint32_t curiosidadDuracion = 0;
uint32_t proximaCuriosidad = 0;
float miradaPedidoX = 0;
float miradaPedidoY = 0;
float miradaActualX = 0;
float miradaActualY = 0;
float tiltPedido = 0;
float tiltActual = 0;
float hojaVaiven = 0;

GestoEspontaneo gesto = GESTO_NADA;
uint32_t gestoDesde = 0;
uint32_t gestoDuracion = 0;
uint32_t proximoGesto = 0;

int saltosRestantes = 0;
uint32_t saltoDesde = 0;
bool saltando = false;

Gota gotas[2];
bool generarGotas = false;
uint32_t llantoDesde = 0;

int felicidad = BITO_FELICIDAD_INICIAL;
Reaccion reaccion = REACCION_NADA;
uint32_t reaccionDesde = 0;
uint32_t reaccionDuracion = 0;
uint32_t ultimaInteraccion = 0;
uint32_t ultimoEventoFeliz = 0;
uint32_t ultimoPasoRegreso = 0;
int atencionX = 120;
int atencionY = 120;

Contacto contacto;
PuntoToque inicioSensor{};
constexpr int HISTORIAL_TOQUES = 8;
char historialToques[HISTORIAL_TOQUES][80] = {};
int siguienteToque = 0;
uint32_t ultimaSuelta = 0;
Mensajes mensajes;
int cartelY = 0;

static float clampf(float v, float a, float b) {
  return v < a ? a : (v > b ? b : v);
}
static float lerpf(float a, float b, float t) { return a + (b - a) * t; }
static float suave(float t) {
  t = clampf(t, 0.f, 1.f);
  return t * t * (3.f - 2.f * t);
}
static int iround(float v) { return int(v + (v >= 0.f ? 0.5f : -0.5f)); }

static uint32_t azarEntre(uint32_t a, uint32_t b) {
  if (b <= a) return a;
  return a + (esp_random() % (b - a + 1));
}

static uint32_t esperaCuriosidad() {
  if (BITO_FAST_TEST) return azarEntre(BITO_CURIOSIDAD_MIN_MS_RAPIDO, BITO_CURIOSIDAD_MAX_MS_RAPIDO);
  const int factor = Vida::rasgos().caracter == Vida::CURIOSO ? 85 : 100;
  return azarEntre(BITO_CURIOSIDAD_MIN_MS, BITO_CURIOSIDAD_MAX_MS) * factor / 100 *
         (descanso.etapa == Descanso::DIA ? 1 : 2);
}

static uint32_t esperaGesto() {
  const int pausa = Vida::estado().etapa == Vida::VEJEZ ? 140 : 100;
  if (BITO_FAST_TEST) return azarEntre(BITO_GESTO_MIN_MS_RAPIDO, BITO_GESTO_MAX_MS_RAPIDO) * pausa / 100;
  if (descanso.etapa == Descanso::SOMNOLENCIA) return azarEntre(35000, 65000);
  const int factor[] = {100, 120, 85, 100};
  return azarEntre(BITO_GESTO_MIN_MS, BITO_GESTO_MAX_MS) * factor[Vida::rasgos().caracter] / 100 *
         (descanso.etapa == Descanso::CALMA ? 2 : 1) * pausa / 100;
}

static bool ojosPuedenParpadear(const Pose &p) {
  return p.ojoFeliz < 0.45f && p.ojoLlanto < 0.45f;
}

static EstiloOjo estiloDe(const Pose &p) {
  if (p.ojoLlanto > 0.55f) return OJO_LLANTO;
  if (p.ojoFeliz > 0.55f) return OJO_FELIZ;
  return OJO_OVAL;
}

static Pose poseBase() {
  Pose p{};
  p.squashX = 1.f;
  p.squashY = 1.f;
  p.sombra = 1.f;
  p.ojoAbierto = 1.f;
  p.bocaAncho = 34.f;
  p.bocaCurva = 0.72f;
  return p;
}

static Pose poseDe(Emocion e) {
  Pose p = poseBase();
  switch (e) {
    case MUY_CONTENTO:
      p.ojoFeliz = 1.f;
      p.ojoAbierto = 1.f;
      p.bocaCurva = 1.f;
      p.bocaAncho = 40.f;
      break;
    case SERIO:
      p.ojoAbierto = 0.82f;
      p.miradaY = 2.f;
      p.cejaPlana = 1.f;
      p.bocaCurva = 0.f;
      p.bocaAncho = 22.f;
      break;
    case TRISTE:
      p.bodyDY = 4.f;
      p.brazo = -1.f;
      p.hojaCaida = 0.72f;
      p.miradaY = 3.2f;
      p.cejaTriste = 0.75f;
      p.brilloHumedo = 1.f;
      p.bocaCurva = -0.78f;
      p.bocaAncho = 28.f;
      p.ojoAbierto = 0.9f;
      break;
    case MUY_TRISTE:
      p.bodyDY = 5.f;
      p.brazo = -1.f;
      p.hojaCaida = 1.f;
      p.ojoLlanto = 1.f;
      p.cejaTriste = 1.f;
      p.bocaCurva = -0.35f;
      p.bocaAbierta = 0.78f;
      p.bocaAncho = 30.f;
      p.llanto = 1.f;
      break;
    case CONTENTO:
    default:
      break;
  }
  return p;
}

static Pose mezclar(const Pose &a, const Pose &b, float t) {
  Pose p;
  p.bodyDX = lerpf(a.bodyDX, b.bodyDX, t);
  p.bodyDY = lerpf(a.bodyDY, b.bodyDY, t);
  p.squashX = lerpf(a.squashX, b.squashX, t);
  p.squashY = lerpf(a.squashY, b.squashY, t);
  p.brazo = lerpf(a.brazo, b.brazo, t);
  p.hojaCaida = lerpf(a.hojaCaida, b.hojaCaida, t);
  p.hojaVaiven = lerpf(a.hojaVaiven, b.hojaVaiven, t);
  p.hojaAgite = lerpf(a.hojaAgite, b.hojaAgite, t);
  p.sombra = lerpf(a.sombra, b.sombra, t);
  p.ojoAbierto = lerpf(a.ojoAbierto, b.ojoAbierto, t);
  p.ojoFeliz = lerpf(a.ojoFeliz, b.ojoFeliz, t);
  p.ojoLlanto = lerpf(a.ojoLlanto, b.ojoLlanto, t);
  p.miradaX = lerpf(a.miradaX, b.miradaX, t);
  p.miradaY = lerpf(a.miradaY, b.miradaY, t);
  p.cejaPlana = lerpf(a.cejaPlana, b.cejaPlana, t);
  p.cejaTriste = lerpf(a.cejaTriste, b.cejaTriste, t);
  p.bocaCurva = lerpf(a.bocaCurva, b.bocaCurva, t);
  p.bocaAbierta = lerpf(a.bocaAbierta, b.bocaAbierta, t);
  p.bocaAncho = lerpf(a.bocaAncho, b.bocaAncho, t);
  p.lengua = lerpf(a.lengua, b.lengua, t);
  p.brilloHumedo = lerpf(a.brilloHumedo, b.brilloHumedo, t);
  p.llanto = lerpf(a.llanto, b.llanto, t);
  return p;
}

bool i2cLeer(uint8_t addr, uint8_t registro, uint8_t *datos, size_t cantidad) {
  Wire.beginTransmission(addr);
  Wire.write(registro);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(addr, cantidad) != cantidad) return false;
  for (size_t i = 0; i < cantidad; ++i) datos[i] = Wire.read();
  return true;
}

bool i2cEscribir(uint8_t addr, uint8_t registro, uint8_t valor) {
  Wire.beginTransmission(addr);
  Wire.write(registro);
  Wire.write(valor);
  return Wire.endTransmission() == 0;
}

bool chipTouchConocido(uint8_t id) {
  return id == 0xB4 || id == 0xB5 || id == 0xB6 || id == 0xB7 || id == 0x20;
}

bool iniciarTouch() {
  Wire.begin(SDA_I2C, SCL_I2C);
  pinMode(INT_TOUCH, INPUT_PULLUP);
  delay(50);

  uint8_t id = 0;
  if (!i2cLeer(CST816_ADDR, CST816_REG_CHIP_ID, &id, 1) || !chipTouchConocido(id)) {
    Serial.printf("CST816 no detectado (id=0x%02X)\n", id);
    return false;
  }

  i2cEscribir(CST816_ADDR, CST816_REG_SIN_REPOSO, 0x01);
  i2cEscribir(CST816_ADDR, CST816_REG_MOVIMIENTO, 0x06);
  i2cEscribir(CST816_ADDR, CST816_REG_IRQ, 0x70);
  i2cEscribir(CST816_ADDR, CST816_REG_AUTORESET, 0x00);
  Serial.printf("CST816 listo (id=0x%02X)\n", id);
  return true;
}

bool leerToque(int &x, int &y, bool &abajo) {
  if (!touchListo) return false;

  uint8_t d[6];
  if (!i2cLeer(CST816_ADDR, CST816_REG_DATOS, d, 6)) return false;

  const uint8_t dedos = d[1];
  const uint8_t evento = d[2] >> 6;
  const bool hayDedo = dedos != 0x00 && dedos != 0xFF && (dedos & 0x0F) == 1 && evento != 0x01;

  if (hayDedo) {
    const int rawX = ((d[2] & 0x0F) << 8) | d[3];
    const int rawY = ((d[4] & 0x0F) << 8) | d[5];
    if (BITO_DEBUG && !toqueAbajoAntes) inicioSensor = {rawX, rawY};
    const PuntoToque punto = PuntoToque::desdeSensor(rawX, rawY);
    x = punto.x;
    y = punto.y;
    toqueSoltarCuenta = 0;
  } else {
    // Durante la confirmación de suelta no repetir la última coordenada.
    if (!toqueAbajoAntes || ++toqueSoltarCuenta < TOQUE_SOLTAR_MUESTRAS) return false;
  }
  abajo = hayDedo;
  return true;
}

void pedirEmocion(Emocion nueva, uint32_t ahora) {
  if (nueva == emocion && !enTransicion) return;
  poseDesde = poseVisible;
  emocionDesde = emocion;
  emocion = nueva;
  estiloDesde = estiloDe(poseDesde);
  estiloHacia = estiloDe(poseDe(nueva));
  enTransicion = true;
  transicionDesde = ahora;
  if (nueva == MUY_CONTENTO) {
    saltosRestantes = 2;
    saltando = false;
  } else {
    saltosRestantes = 0;
    saltando = false;
  }
  if (nueva == MUY_TRISTE) {
    generarGotas = true;
    llantoDesde = ahora;
  } else {
    generarGotas = false;
    for (int i = 0; i < 2; ++i) {
      if (gotas[i].activa) gotas[i].vy += 1.6f;
    }
  }
}

void avanzarEmocion(uint32_t ahora) {
  Emocion siguiente = CONTENTO;
  switch (emocion) {
    case CONTENTO:
      siguiente = MUY_CONTENTO;
      break;
    case MUY_CONTENTO:
      siguiente = SERIO;
      break;
    case SERIO:
      siguiente = TRISTE;
      break;
    case TRISTE:
      siguiente = MUY_TRISTE;
      break;
    case MUY_TRISTE:
    default:
      siguiente = CONTENTO;
      break;
  }
  pedirEmocion(siguiente, ahora);
}

static int clampi(int v, int a, int b) {
  return v < a ? a : (v > b ? b : v);
}

Emocion emocionDesdeFelicidad(int valor) {
  if (Vida::estado().etapa == Vida::NINEZ) {
    if (Bateria::baja()) return TRISTE;
    return valor > 79 ? MUY_CONTENTO : CONTENTO;
  }
  if (valor <= 19) return MUY_TRISTE;
  if (valor <= 39) return TRISTE;
  if (valor <= 59) return SERIO;
  if (valor <= 79) return CONTENTO;
  return MUY_CONTENTO;
}

void ajustarFelicidad(int delta) {
  felicidad = clampi(felicidad + delta, 0, 100);
}

void sincronizarEmocion(uint32_t ahora) {
  if (BITO_DEBUG_EXPRESSIONS || juego.activo() || bano.activo() || enEscena()) return;
  const Emocion deseada = emocionDesdeFelicidad(felicidad);
  if (deseada != emocion) pedirEmocion(deseada, ahora);
  if (deseada == MUY_TRISTE) generarGotas = (reaccion != REACCION_CARICIA && reaccion != REACCION_COSQUILLAS);
}

void iniciarReaccion(Reaccion nueva, uint32_t ahora, uint32_t duracion) {
  reaccion = nueva;
  reaccionDesde = ahora;
  reaccionDuracion = duracion;
  ultimaInteraccion = ahora;
  if (nueva == REACCION_COSQUILLAS) {
    saltosRestantes = 3;
    saltando = false;
  }
  if (nueva == REACCION_CARICIA || nueva == REACCION_COSQUILLAS) {
    generarGotas = false;
    Diario::mimo();
  }
  if (BITO_DEBUG) Serial.printf("Reaccion %u felicidad %d\n", unsigned(nueva), felicidad);
}

void terminarReaccion(uint32_t ahora) {
  reaccion = REACCION_NADA;
  poseDesde = poseVisible;
  sincronizarEmocion(ahora);
  if (!enTransicion) {
    enTransicion = true;
    transicionDesde = ahora;
    estiloDesde = estiloDe(poseDesde);
    estiloHacia = estiloDe(poseDe(emocion));
  }
}

bool puedeEventoFeliz(uint32_t ahora) {
  return ahora - ultimoEventoFeliz >= BITO_EVENTO_ESPERA_MS;
}

void reconocerCaricia(uint32_t ahora) {
  if (animo.activo()) {
    animo.programar(ahora, azarEntre);
    proximaCuriosidad = ahora + esperaCuriosidad();
    proximoGesto = ahora + esperaGesto();
  }
  if (puedeEventoFeliz(ahora)) {
    ultimoEventoFeliz = ahora;
    ajustarFelicidad(BITO_FELICIDAD_CARICIA);
    Vida::cuidado();
  }
  iniciarReaccion(REACCION_CARICIA, ahora, BITO_CARICIA_MS);
  AudioBito::cantar(CHIRP_AFFECTION, true);
  ++cantidadGestos;
  // La caricia lo inspira. Las siguientes no estiran la espera.
  if (!cancionPendiente && !descanso.vigilia) {
    cancionPendiente = true;
    cancionEn = ahora + BITO_CANCION_CARICIA_MS;
  }
  compania.contacto(Vida::estado().actividadMs);
  if (BITO_DEBUG) Serial.printf("Caricia felicidad %d\n", felicidad);
}

void reconocerCosquillas(uint32_t ahora) {
  if (puedeEventoFeliz(ahora)) {
    ultimoEventoFeliz = ahora;
    ajustarFelicidad(BITO_FELICIDAD_COSQUILLAS);
    Vida::cuidado();
  }
  iniciarReaccion(REACCION_COSQUILLAS, ahora, BITO_COSQUILLAS_MS);
  AudioBito::cantar(CHIRP_HAPPY, true);
  ++cantidadGestos;
  compania.contacto(Vida::estado().actividadMs);
  if (BITO_DEBUG) Serial.printf("Cosquillas felicidad %d\n", felicidad);
}

void reconocerAtencion(uint32_t ahora, int x, int y) {
  atencionX = x;
  atencionY = y;
  iniciarReaccion(REACCION_ATENCION, ahora, BITO_ATENCION_MS);
  AudioBito::cantar(CHIRP_CURIOUS, true);
  ++cantidadGestos;
  compania.contacto(Vida::estado().actividadMs);
  parpadeando = true;
  parpadeoDesde = ahora;
  parpadeoDuracion = 160;
  if (Juegos::invitaPorToque(azarEntre(1, BITO_JUEGO_TOQUE_UNO_DE)))
    juegoPendienteToque = true;
}

const char *nombreToque() {
  switch (contacto.resultado) {
    case REACCION_CARICIA: return "CARICIA";
    case REACCION_COSQUILLAS: return "COSQUILLAS";
    case REACCION_ATENCION: return "ATENCION";
    default: return "SIN GESTO";
  }
}

void registrarToque(uint32_t ahora) {
  if (!BITO_DEBUG) return;
  ultimaSuelta = ahora;
  char *linea = historialToques[siguienteToque];
  snprintf(linea, sizeof(historialToques[0]), "%u %s raw=%d,%d LCD=%d,%d -> %d,%d %u ms F%d",
           unsigned(contacto.desde), nombreToque(), inicioSensor.x, inicioSensor.y,
           contacto.inicio.x, contacto.inicio.y,
           contacto.posicion.x, contacto.posicion.y, unsigned(ahora - contacto.desde), felicidad);
  siguienteToque = (siguienteToque + 1) % HISTORIAL_TOQUES;
  Serial.println(linea);
}

void actualizarFelicidad(uint32_t ahora) {
  if (BITO_DEBUG_EXPRESSIONS) return;
  if (felicidad <= BITO_FELICIDAD_REPOSO) return;
  const bool pico = felicidad > BITO_FELICIDAD_PICO;
  const uint32_t calma = pico ? BITO_PICO_CALMA_MS
                              : (BITO_FAST_TEST ? BITO_CALMA_REGRESO_MS_RAPIDO : BITO_CALMA_REGRESO_MS);
  const uint32_t paso = pico ? BITO_PICO_PASO_MS
                             : (BITO_FAST_TEST ? BITO_PASO_REGRESO_MS_RAPIDO : BITO_PASO_REGRESO_MS);
  if (ahora - ultimaInteraccion < calma) return;
  if (ahora - ultimoPasoRegreso < paso) return;
  ultimoPasoRegreso = ahora;
  ajustarFelicidad(-1);
  if (reaccion == REACCION_NADA) sincronizarEmocion(ahora);
}

// Compone de a un intento por cuadro. Si cambia la etapa o cae la tarde, empieza de nuevo.
void inventar() {
  const bool ninez = Vida::estado().etapa < Vida::JUVENTUD, vejez = Vida::estado().etapa == Vida::VEJEZ;
  const bool calma = descanso.etapa == Descanso::CALMA || descanso.etapa == Descanso::SOMNOLENCIA;
  const int estilo = Vida::estado().etapa * 2 + calma;
  if (estilo != estiloTaller) {
    estiloTaller = estilo;
    Inventiva::Azar az{esp_random()};
    taller.empezar(esp_random(), Inventiva::elegirEstilo(az, ninez, vejez, calma));
  }
  for (int i = 0; i < 2; ++i) taller.avanzar();
}

bool cantarInventada(bool apurada) {
  if (!(apurada ? taller.sirve() : taller.lista())) return false;
  Melodia melodia;
  Inventiva::interpretar(taller.estilo, taller.mejor, melodia);
  if (!AudioBito::cantarInventada(melodia)) return false;
  taller.entregar(melodia);
  estiloTaller = -1;  // la próxima, con otro compás y otro tempo
  ++cantidadInventadas;
  return true;
}

// La canción de después de una caricia. Espera a que termine lo que esté haciendo.
void atenderInspiracion(uint32_t ahora, bool ocupado) {
  if (!cancionPendiente || !plazoCumplido(ahora, cancionEn)) return;
  if (!sonidoPermitido || Bateria::baja() || ahora - cancionEn > 10UL * 60000) {
    cancionPendiente = false;
    return;
  }
  if (ocupado || !cantarInventada(true)) return;
  cancionPendiente = false;
  Diario::cancion(), ++cantidadCanciones;
  programarCanto(ahora);
}

// Escenas propias que mandan sobre el ánimo, los gestos y los carteles.
bool enEscena() {
  return tormenta.activa() || regalo.activo() || preguntar.activo || nave.activa() || bengala.activa();
}

// Sale solo si no corta nada: ni juego, ni comida, ni canción, ni mimo.
bool banoLibre(uint32_t ahora) {
  return descanso.etapa == Descanso::DIA && !bano.activo() && !descanso.despertando && Vida::estado().etapa != Vida::HUEVO &&
         !nacimiento.presentando && !crecimiento.activo && !Bateria::baja() && !juego.activo() &&
         !juegoPendienteToque && Merienda::escena().fase == Merienda::CALMA && !mensajes.actual &&
         reaccion == REACCION_NADA && !toqueAbajoAntes && !enTransicion && !saltando && !saltosRestantes &&
         gesto == GESTO_NADA && !animo.activo() && !momento.activo() && !enEscena() && !ocupacion.leyendo() && !ocupacion.vueltas && !cancionPendiente && !hambriento() &&
         !paseo.enRegreso(ahora) && !descanso.cabeceando && !saludoPendiente &&
         !(celebraCargaHasta && ahora < celebraCargaHasta) && AudioBito::permiteAutomatico(ahora);
}

void atenderBano(uint32_t ahora) {
  if (bano.fase == Bano::APURO) {
    cartelBano.preparar("Fui al baño");
    curiosidad = CUR_NADA;
    miradaPedidoX = miradaPedidoY = tiltPedido = 0.f;
    AudioBito::cantar(CHIRP_CURIOUS, true);
  } else if (bano.fase == Bano::VUELVE) {
    mensajes.programar(ahora, azarEntre);
    AudioBito::cantar(CHIRP_HAPPY, true);
  } else if (bano.fase == Bano::LAVADO) {
    mensajes.pedirExacta(FRASE_MANOS, ahora, Carga::visible(), Bano::LAVADO_MS);
  } else if (bano.fase == Bano::NADA) {
    programarJuego(ahora);
    proximaCuriosidad = ahora + esperaCuriosidad();
    proximoGesto = ahora + esperaGesto();
  }
}

// Desde afuera contesta. No cuenta como mimo.
void golpearBano(uint32_t ahora) {
  if (!bano.ausente() || (mensajes.actual && ahora - mensajes.desde < 1500)) return;
  mensajes.pedirExacta(bano.respuestas++ % 2 ? FRASE_YA_VOY : FRASE_OCUPADO, ahora, Carga::visible(), 4000);
  AudioBito::cantar(CHIRP_CURIOUS, true);
}

void atenderSerial(uint32_t ahora) {
  // Volver a evaluar el horario incluso si llegan comandos continuamente.
  for (int i = 0; i < 8 && Serial.available() > 0; ++i) {
    const char c = char(Serial.read());
    if (Arranque::comando(c, ahora, felicidad)) continue;
    // Contadores acumulados para comparar dos muestras, sin activar el modo de prueba.
    if (c == 'v') {
      Bateria::informar(true);
      continue;
    }
    if (c == '!') {
      Arranque::informar();
      Vida::informar();
      Partituras::informar();
      Merienda::informar();
      Recuerdos::informar();
      Diario::informar();
      Serial.printf("paseo=%d regreso=%d\n", paseo.paseando, paseo.enRegreso(ahora));
      Bateria::informar(false);
      Suspension::informar();
      Serial.printf("animo=%d fase_ms=%u ensayo_p=%d felicidad=%d\n", int(animo.fase),
                    unsigned(animo.transcurrido), ensayoPensativo, felicidad);
      Serial.printf("escala=%u oro=%u creciendo=%d\n", unsigned(crecimiento.escala),
                    unsigned(crecimiento.oro), crecimiento.activo);
      Serial.printf("BITO 1.11.0 ms=%u cuadros=%u max_ms=%u heap=%u min=%u bloque=%u "
                    "touch=%d audio=%d carteles=%u visible=%d cantos_idle=%u rapido=%d juegos=%d\n",
                    unsigned(ahora), unsigned(cuadros), unsigned(intervaloMaximo),
                    unsigned(ESP.getFreeHeap()), unsigned(ESP.getMinFreeHeap()),
                    unsigned(ESP.getMaxAllocHeap()), touchListo, AudioBito::disponible(),
                    unsigned(cantidadCarteles), mensajes.actual != nullptr,
                    unsigned(cantidadCantosAutonomos), BITO_FAST_TEST, BITO_JUEGOS);
      Serial.printf("modo=%u trinos=%u canciones=%u sonido_cartel=%u hambre=%u gestos=%u "
                    "maceta=%u pedidos=%u juego=%u\n",
                    unsigned(compania.modo), unsigned(cantidadTrinos), unsigned(cantidadCanciones),
                    unsigned(cantidadSonidoCartel), unsigned(cantidadHambre), unsigned(cantidadGestos),
                    unsigned(cantidadMaceta), unsigned(cantidadPedidos), unsigned(juego.tipo));
      Serial.printf("inventadas=%u candidatas=%d bano=%u bano_hecho=%d bano_segundo=%d\n",
                    unsigned(cantidadInventadas), taller.candidatas, unsigned(bano.fase), bano.hecho,
                    bano.momento);
      Serial.printf("momento=%u cancion_pendiente=%d\n", unsigned(momento.tipo), cancionPendiente);
      Serial.printf("regalo=%u tipo=%u recibidos=%u en_cola=%u\n", unsigned(regalo.fase),
                    unsigned(regalo.tipo), unsigned(regalo.recibidos), unsigned(regalo.pedidos));
      Serial.printf("lugar=%d accion=%u libro=%u libros=%u versos=%u libro_s=%d\n", int(ocupacion.x),
                    unsigned(ocupacion.accion), unsigned(ocupacion.lectura), unsigned(cantidadLibros), unsigned(cantidadVersos),
                    int(int32_t(ocupacion.libroProximo - ahora) / 1000));
      Serial.printf("tormenta=%u golpes=%u tormentas=%u falta_s=%d\n", unsigned(tormenta.fase),
                    unsigned(tormenta.golpes), unsigned(cantidadTormentas),
                    int(int32_t(tormenta.proxima - ahora) / 1000));
      Serial.printf("siesta=%d cabeceo=%d sin_contacto_s=%u limite_s=%u\n", descanso.siesta,
                    descanso.cabeceando, unsigned((ahora - descanso.ultimoContacto) / 1000),
                    unsigned(BITO_SIESTA_MS / 1000));
      Serial.printf("rutina=%d luz=%d despertar=%d vigilia=%d velada=%d ", int(descanso.etapa), nivelLuz,
                    descanso.despertando, descanso.vigilia, descanso.velada);
      Serial.printf("segundos_dia=%d ajuste=%d sonido=%d PA=%d\n", segundosLocales,
                    int(editor.campo), sonidoPermitido, digitalRead(BITO_PA_CTRL));
      Carga::informar();
      continue;
    }
    if (BITO_CARGA_SIMULAR && (c == 'r' || c == 's' || c == 't' || c == 'u' || c == 'w')) {
      Carga::simular(c, ahora);
      Carga::informar();
      continue;
    }
    if (c == 'm' && descanso.etapa != Descanso::NOCHE) {
      Suspension::probarMovimiento();
      continue;
    }
    if (editor.abierto() || descanso.dormido() || Vida::estado().etapa == Vida::HUEVO ||
        nacimiento.presentando) continue;
    if (Vida::estado().etapa == Vida::NINEZ && (c == 'p' || c == '1' || c == '2')) continue;
    if (c == 'p') {
      ensayoPensativo = descanso.etapa == Descanso::DIA && !Bateria::baja() &&
                        emocion != MUY_TRISTE && !animo.activo();
      Serial.println(ensayoPensativo ? "Ensayo al quedar libre" : "Ensayo no disponible");
      continue;
    }
    if (c == 'x') {
      Serial.println(cantarInventada(false) ? "Melodia inventada" : "Melodia: todavia no se puede");
      continue;
    }
    if (c == 'y') {
      if (banoLibre(ahora)) {
        momento.empezar(ahora, Momentos::Tipo(momento.ultimo % Momentos::TIPOS + 1));
        Serial.printf("Momento %u\n", unsigned(momento.tipo));
      } else Serial.println("Momento: ahora no se puede");
      continue;
    }
    // Siesta de prueba, aunque esté enchufado. Al suspender se corta el USB.
    if (c == '#') {
      if (editor.abierto() || descanso.dormido() || descanso.vigilia || descanso.cabeceando ||
          Vida::estado().etapa == Vida::HUEVO || nacimiento.presentando || bano.activo() || juego.activo() ||
          tormenta.activa() || ocupacion.leyendo()) {
        Serial.println("Siesta: ahora no se puede");
        continue;
      }
      empezarSiesta(ahora);
      Serial.println("Siesta de prueba");
      continue;
    }
    // Tormenta de prueba. Con una en curso, pasa directo a la lluvia o la termina.
    if (c == '%') {
      if (tormenta.activa()) {
        if (tormenta.fase < Tormenta::LLUVIA) tormenta.adelantar(ahora);
        else tormenta.despejar();
      } else if (!banoLibre(ahora)) {
        Serial.println("Tormenta: ahora no se puede");
        continue;
      } else empezarTormenta(ahora);
      Serial.printf("Tormenta fase=%u\n", unsigned(tormenta.fase));
      continue;
    }
    // Un regalo, como con el botón.
    if (c == '+') {
      if (!descanso.dormido() && !editor.abierto()) apretarMas(ahora);
      Serial.printf("Menu %d opcion %u regalos %u\n", menu.abierto, unsigned(menu.indice), unsigned(regalo.pedidos));
      continue;
    }
    // El botón «-» y el toque que elige, por serie.
    if (c == '-' || c == '>') {
      if (editor.abierto()) continue;
      if (c == '-' && descanso.etapa == Descanso::NOCHE && !descanso.velada) menuDeNoche(ahora);
      else if (descanso.dormido()) continue;
      else if (c == '-') apretarMenos(ahora);
      else if (menu.abierto) pedirEvento(ahora, menu.elegir());
      Serial.printf("Menu %d opcion %u pedido %u\n", menu.abierto, unsigned(menu.indice), unsigned(pedido));
      continue;
    }
    // Diez versitos por serie, sin mostrarlos.
    if (c == '&') {
      for (int k = 0; k < 10; ++k)
        if (mensajes.actual != &fraseVerso && inventarVerso()) Serial.println(versos.texto);
      continue;
    }
    // Libro de prueba. Con uno abierto, lo guarda.
    if (c == '$') {
      if (ocupacion.leyendo()) ocupacion.cerrarLibro(ahora);
      else if (!banoLibre(ahora)) {
        Serial.println("Libro: ahora no se puede");
        continue;
      } else abrirLibro(ahora);
      Serial.printf("Libro %u\n", unsigned(ocupacion.lectura));
      continue;
    }
    // Paseo de prueba.
    if (c == '=') {
      if (ocupacion.leyendo() || !banoLibre(ahora)) Serial.println("Paseo: ahora no se puede");
      else ocupacion.pasear(ahora, topePaseo(), azarEntre);
      continue;
    }
    if (c == 'z') {
      const bool sale = !bano.activo() && banoLibre(ahora);
      if (sale) {
        bano.empezar(ahora);
        atenderBano(ahora);
      }
      Serial.println(sale ? "Va al bano" : "Bano: ahora no se puede");
      continue;
    }
    if (c >= 'a' && c <= 'g') {
      if ((c == 'a' || c == 'g') && animo.visible(emocion) >= SERIO) continue;
      AudioBito::cantar(Canto(c - 'a'), true);
      continue;
    }
    if (c >= 'h' && c <= 'j') {
      if (animo.visible(emocion) >= SERIO) continue;
      Partituras::pedirVariante(1);
      Partituras::pedirFragmento(false);
      AudioBito::cantar(Canto(TEMA_1 + (c - 'h')), true);
      continue;
    }
    if (c >= 'k' && c <= 'q') {
      if (animo.visible(emocion) >= SERIO) continue;
      Partituras::pedirVariante(2 + (c - 'k'));
      Partituras::pedirFragmento(false);
      AudioBito::cantar(TEMA_1, true);
      continue;
    }
    if (c == 'u') {
      if (animo.visible(emocion) >= SERIO) continue;
      static int pasoOido = 0;
      static uint32_t mezclaOido = 0;
      if (!mezclaOido) mezclaOido = esp_random() | 1u;
      int tema = 0, variante = 1;
      bool fragmento = false;
      if (!Partituras::piezaOido(pasoOido, mezclaOido, tema, variante, fragmento)) {
        pasoOido = 0;
        mezclaOido = esp_random() | 1u;
        Partituras::piezaOido(pasoOido, mezclaOido, tema, variante, fragmento);
      }
      Partituras::pedirVariante(variante);
      Partituras::pedirFragmento(fragmento);
      Serial.printf("oido=%d tema=%d variante=%d fragmento=%d\n", pasoOido, tema + 1, variante, fragmento);
      AudioBito::cantar(Canto(TEMA_1 + tema), true);
      pasoOido = pasoOido >= 11 ? 0 : pasoOido + 1;
      continue;
    }
    if (BITO_DEBUG && c == '?') {
      Serial.println("Historial tactil:");
      for (int i = 0; i < HISTORIAL_TOQUES; ++i) {
        const char *linea = historialToques[(siguienteToque + i) % HISTORIAL_TOQUES];
        if (*linea) Serial.println(linea);
      }
      continue;
    }
    if (c == '1') felicidad = 10;
    else if (c == '2') felicidad = 30;
    else if (c == '3') felicidad = 50;
    else if (c == '4' || c == '0' || c == 'r') felicidad = 70;
    else if (c == '5') felicidad = 90;
    else continue;
    ensayoPensativo = false;
    animo.programar(ahora, azarEntre);
    reaccion = REACCION_NADA;
    sincronizarEmocion(ahora);
    Serial.printf("felicidad %d\n", felicidad);
  }
}

void programarJuego(uint32_t ahora) {
  juego.programar(ahora, BITO_JUEGO_MIN_MS, BITO_JUEGO_MAX_MS);
}

// Cada juego se anuncia con un trino. Si todavía suena la respuesta a un toque, espera.
void empezarJuego(uint32_t ahora) {
  const Juegos::Tipo elegido = juego.siguiente(descanso.etapa == Descanso::CALMA);
  if (elegido == Juegos::NINGUNO || !juego.empezar(ahora, elegido)) return programarJuego(ahora);
  AudioBito::cantar(CHIRP_HAPPY, true);
}

// Apagada o plena, la maneja el pin común. El PWM queda solo para la luz tenue.
void ponerLuz(int nivel) {
  if (nivel == nivelLuz) return;
  if (nivel > 0 && nivel < Brillo::PLENO) {
    if (!luzConPwm) luzConPwm = ledcAttach(LUZ, 5000, 8);
    if (luzConPwm) {
      ledcWrite(LUZ, nivel);
      nivelLuz = nivel;
      return;
    }
    nivel = Brillo::PLENO;  // sin PWM, luz plena
  }
  if (luzConPwm) {
    ledcDetach(LUZ);
    pinMode(LUZ, OUTPUT);
    luzConPwm = false;
  }
  digitalWrite(LUZ, nivel ? HIGH : LOW);
  nivelLuz = nivel;
}

void encenderLuz(uint32_t ahora) {
  const bool tenue = Brillo::toca(ahora, descanso.ultimoContacto) && !descanso.vigilia &&
                     !nacimiento.presentando && !Carga::visible() && !Carga::detector().usb;
  const int nivel = brillo.actualizar(ahora, tenue);
  ponerLuz(nivel);
}

// Todo contacto o movimiento posterga la siesta. Devuelve true si lo despertó.
bool registrarContacto(uint32_t ahora) {
  siestaPedida = false;
  if (descanso.despertarSiesta(ahora)) {
    cambiarRutina(ahora, false, true);
    // El dedo que lo despierta no es una caricia: esperar a que se levante.
    consumirContacto = toqueAbajoAntes = true;
    toqueSoltarCuenta = 0;
    saludoPendiente = true;
    return true;
  }
  if (descanso.cabeceando && mensajes.actual == &FRASE_SIESTA) mensajes.ocultar(ahora, azarEntre);
  descanso.contacto(ahora);
  return false;
}

// Decide la siesta con BITO libre y saluda cuando termina de estirarse.
void atenderSiesta(uint32_t ahora) {
  if (saludoPendiente && !descanso.despertando && !mensajes.actual && reaccion == REACCION_NADA) {
    saludoPendiente = false;
    mensajes.pedirExacta(FRASE_VOLVISTE, ahora, Carga::visible(), 6000);
    if (sonidoPermitido && !Bateria::baja()) AudioBito::cantar(CHIRP_HAPPY, true);
  }
  // Enchufado no hace falta ahorrar.
  if (Carga::visible() || Carga::detector().usb) {
    if (!descanso.cabeceando) descanso.contacto(ahora);
    return;
  }
  if (!descanso.tocaSiesta(ahora) || modoDemo || bano.activo() || juego.activo() || momento.activo() || enEscena() ||
      ocupacion.leyendo() || mensajes.actual || reaccion != REACCION_NADA || crecimiento.activo || cancionPendiente ||
      Merienda::escena().fase == Merienda::COMIDA || digitalRead(BITO_PA_CTRL))
    return;
  empezarSiesta(ahora);
}

void empezarSiesta(uint32_t ahora) {
  descanso.empezarCabeceo(ahora);
  reprogramarEscena(ahora);
  programarJuego(ahora);
  momento.programar(ahora, azarEntre);
  juegoPendienteToque = false;
  curiosidad = CUR_NADA;
  miradaPedidoX = miradaPedidoY = tiltPedido = 0.f;
  mensajes.pedirExacta(FRASE_SIESTA, ahora, Carga::visible(), Descanso::CABECEO_MS + 1000);
}

void actualizarToque(uint32_t ahora) {
  if (editor.abierto() && !touchListo) return;
  if (modoDemo) {
    if (plazoCumplido(ahora, proximoDemo)) {
      avanzarEmocion(ahora);
      proximoDemo = ahora + DEMO_MS;
    }
    return;
  }

  if (ahora - ultimaLecturaToque < BITO_TOQUE_MUESTREO_MS) return;
  ultimaLecturaToque = ahora;
  int x = 0, y = 0;
  bool abajo = false;
  if (!leerToque(x, y, abajo)) return;
  if (abajo && registrarContacto(ahora)) return;
  if (menu.abierto) {
    // Cualquier lugar de la pantalla elige la opción marcada.
    if (abajo && !toqueAbajoAntes) pedirEvento(ahora, menu.elegir());
    consumirContacto = toqueAbajoAntes = abajo;
    return;
  }

  if (preguntar.activo) {
    preguntar.dedo(ahora, abajo);
    consumirContacto = toqueAbajoAntes = abajo;
    return;
  }

  if (abajo && !toqueAbajoAntes && juego.activo()) {
    // Aunque el roce no sea un gesto, el próximo juego espera un plazo nuevo.
    juego.cancelar(ahora, true);
    programarJuego(ahora);
  }

  if (editor.abierto()) {
    consumirContacto = false;
    toqueAbajoAntes = abajo;
    const int minuto = editor.tocar(abajo, ahora);
    if (minuto >= 0) {
      const int64_t instante = sistemaMs();
      reloj.fijar(minuto, instante);
      segundosLocales = reloj.segundoDelDia(instante);
      if (segundosLocales < 0) editor.abrir(-1, ahora, false);
    }
    return;
  }

  if (descanso.dormido() || consumirContacto) {
    consumirContacto = toqueAbajoAntes = abajo;
    return;
  }
  descanso.interactuar(ahora);
  if (Vida::estado().etapa == Vida::HUEVO) {
    // Cada toque cuenta y mueve el huevo. Diez toques adelantan el nacimiento.
    if (abajo) {
      const bool dentro = x >= 60 && x <= 180 && y >= 75 && y <= 230;
      if (!dentro) consumirContacto = true;
      else if (!toqueAbajoAntes) {
        contacto.iniciar(x, y, ahora);
        ultimoMimo = Vida::estado().edadMs;
        Vida::cuidado();
      } else if (contacto.resultado == REACCION_NADA) {
        contacto.acariciar(x, y);
      }
    }
    toqueAbajoAntes = abajo;
    return;
  }
  if (nacimiento.presentando) {
    consumirContacto = toqueAbajoAntes = abajo;
    return;
  }
  if (regalo.activo()) {
    // Son ocho segundos: el dedo no lo interrumpe.
    consumirContacto = toqueAbajoAntes = abajo;
    return;
  }
  if (nave.activa() || bengala.activa()) {
    if (abajo && !toqueAbajoAntes) tocarJuego(ahora, x, y);
    consumirContacto = toqueAbajoAntes = abajo;
    return;
  }
  if (tormenta.tomaToques()) {
    // Cualquier lugar sirve. Un toque o un arrastre es una etapa.
    if (abajo && !toqueAbajoAntes && tormenta.tocar(ahora)) {
      if (sonidoPermitido && !Bateria::baja()) AudioBito::cantar(CHIRP_MESSAGE, true);
      compania.contacto(Vida::estado().actividadMs);
      mensajes.ocultar(ahora, azarEntre);
    }
    consumirContacto = toqueAbajoAntes = abajo;
    return;
  }
  if (ocupacion.leyendo()) {
    // El primer toque es para que guarde el libro. No cuenta como mimo.
    if (abajo && !toqueAbajoAntes && ocupacion.lectura != Ocupacion::CIERRA) {
      ocupacion.cerrarLibro(ahora);
      compania.contacto(Vida::estado().actividadMs);
      if (sonidoPermitido && !Bateria::baja()) AudioBito::cantar(CHIRP_CURIOUS, true);
    }
    consumirContacto = toqueAbajoAntes = abajo;
    return;
  }
  if (!bano.atiende()) {
    if (abajo && !toqueAbajoAntes) golpearBano(ahora);
    consumirContacto = toqueAbajoAntes = abajo;
    return;
  }
  // La planta usa la pantalla. Las zonas de BITO, su tamaño y su lugar.
  const int pantallaX = x, pantallaY = y;
  if (abajo && !toqueAbajoAntes) inicioPantalla = {x, y};
  if (abajo) {
    x = crecimiento.local(x - lienzo->correVisible, BITO_CENTER_X);
    y = crecimiento.local(y, BITO_SOMBRA_Y);
  }
  if (Merienda::escena().aceptaFruta()) {
    if (frutaBloqueada) {
      if (!abajo) frutaBloqueada = false;
      toqueAbajoAntes = abajo;
      return;
    }
    const bool empezoEnFruta = toqueAbajoAntes &&
        Merienda::escena().enFruta(inicioPantalla.x, inicioPantalla.y, ahora);
    if (abajo && (Merienda::escena().enFruta(pantallaX, pantallaY, ahora) || empezoEnFruta)) {
      if (!toqueAbajoAntes) contacto.iniciar(x, y, ahora);
      else {
        const Reaccion evento = contacto.mover(x, y);
        if (evento == REACCION_CARICIA) reconocerCaricia(ahora);
        if (evento == REACCION_COSQUILLAS) reconocerCosquillas(ahora);
      }
      toqueAbajoAntes = true;
      return;
    }
    // Un toque breve alcanza. Al soltar, el CST816 ya no entrega coordenadas.
    if (!abajo && empezoEnFruta &&
        ahora - contacto.desde <= BITO_TOQUE_BREVE_MS &&
        abs(contacto.posicion.x - contacto.inicio.x) +
                abs(contacto.posicion.y - contacto.inicio.y) <= 28 &&
        contacto.resultado == REACCION_NADA) {
      Merienda::mutableEscena().empezarComida(ahora);
      ++cantidadGestos;
      compania.contacto(Vida::estado().actividadMs);
      toqueAbajoAntes = false;
      return;
    }
  } else if (!abajo) {
    frutaBloqueada = false;
  }
  if (BITO_DEBUG_EXPRESSIONS) {
    if (abajo && !toqueAbajoAntes) avanzarEmocion(ahora);
    toqueAbajoAntes = abajo;
    return;
  }

  if (abajo && !toqueAbajoAntes) {
    contacto.iniciar(x, y, ahora);
  } else if (abajo) {
    const Reaccion evento = contacto.mover(x, y);
    if (evento == REACCION_CARICIA) reconocerCaricia(ahora);
    if (evento == REACCION_COSQUILLAS) reconocerCosquillas(ahora);
  } else {
    if (contacto.soltar(ahora) == REACCION_ATENCION)
      reconocerAtencion(ahora, contacto.inicio.x, contacto.inicio.y);
    registrarToque(ahora);
  }

  toqueAbajoAntes = abajo;
}

void actualizarGotas(uint32_t ahora, const Pose &pose) {
  const float ojoY = bitoY(119.f, pose.bodyDY + pose.miradaY);
  for (int i = 0; i < 2; ++i) {
    Gota &g = gotas[i];
    const float origenX = bitoX(i == 0 ? 80.f : 160.f, pose.bodyDX);
    const float origenY = ojoY + 16.f;

    if (!g.activa) {
      if (!generarGotas) continue;
      const uint32_t fase =
          (ahora - llantoDesde + uint32_t(i) * BITO_LAGRIMA_DESFASE_MS) % BITO_LAGRIMA_CICLO_MS;
      if (fase < ahora - ultimoCuadro) {
        g.activa = true;
        g.x = origenX;
        g.y = origenY;
        g.vy = 0.f;
        g.escala = 0.22f;
        g.vida = 1.f;
      }
      continue;
    }

    if (g.escala < 1.f) {
      g.escala = clampf(g.escala + 0.07f, 0.22f, 1.f);
      g.x = origenX;
      g.y = origenY + 6.f * g.escala;
      g.vy = 0.25f;
    } else {
      g.vy += generarGotas ? 0.16f : 0.28f;
      g.y += g.vy;
      g.x += (i == 0 ? -0.12f : 0.12f);
    }

    g.vida -= generarGotas ? 0.010f : 0.040f;
    if (g.y > float(BITO_GROUND_Y - 2) || g.vida <= 0.f) g.activa = false;
  }
}

void elegirCuriosidad(uint32_t ahora) {
  const uint8_t opcion = uint8_t(esp_random() % 7);
  curiosidad = Curiosidad(opcion == 0 ? CUR_FRENTE : opcion);
  if (emocion == SERIO && (esp_random() % 3) != 0) curiosidad = CUR_FRENTE;
  if (emocion == TRISTE && curiosidad == CUR_ARRIBA) curiosidad = CUR_ABAJO;
  curiosidadDesde = ahora;
  curiosidadDuracion = azarEntre(1400, 2800);
  proximaCuriosidad = ahora + curiosidadDuracion + esperaCuriosidad();

  miradaPedidoX = 0.f;
  miradaPedidoY = 0.f;
  tiltPedido = 0.f;
  switch (curiosidad) {
    case CUR_IZQUIERDA:
      miradaPedidoX = -6.f;
      break;
    case CUR_DERECHA:
      miradaPedidoX = 6.f;
      break;
    case CUR_ARRIBA:
      miradaPedidoY = -4.f;
      break;
    case CUR_ABAJO:
      miradaPedidoY = 4.f;
      break;
    case CUR_TILT:
      tiltPedido = (esp_random() & 1) ? 5.f : -5.f;
      miradaPedidoX = tiltPedido * 0.6f;
      break;
    case CUR_FRENTE:
    case CUR_NADA:
    default:
      break;
  }
  if (BITO_DEBUG) Serial.printf("Curiosidad %u\n", unsigned(curiosidad));
}

void elegirGesto(uint32_t ahora) {
  GestoEspontaneo candidatos[8];
  int n = 0;
  if (Bateria::baja() || descanso.etapa == Descanso::SOMNOLENCIA) {
    candidatos[n++] = GESTO_BOSTEZO;
  } else if (emocion == CONTENTO || emocion == MUY_CONTENTO) {
    candidatos[n++] = GESTO_BRAZOS;
    candidatos[n++] = GESTO_HOJAS;
    if (descanso.etapa == Descanso::DIA) candidatos[n++] = GESTO_SALTO;
    candidatos[n++] = GESTO_BALANCEO;
    candidatos[n++] = GESTO_ESTIRAR;
    candidatos[n++] = GESTO_BOSTEZO;
    candidatos[n++] = GESTO_SONRISA;
    if (Vida::rasgos().caracter == Vida::CARINOSO) candidatos[n++] = GESTO_SONRISA;
  } else if (emocion == SERIO) {
    candidatos[n++] = GESTO_HOJAS;
    candidatos[n++] = GESTO_BALANCEO;
    candidatos[n++] = GESTO_ESTIRAR;
    candidatos[n++] = GESTO_BOSTEZO;
  } else if (emocion == TRISTE) {
    candidatos[n++] = GESTO_HOJAS;
    candidatos[n++] = GESTO_BALANCEO;
  }

  if (n == 0) {
    proximoGesto = ahora + esperaGesto();
    return;
  }

  gesto = candidatos[esp_random() % n];
  gestoDesde = ahora;
  switch (gesto) {
    case GESTO_SALTO:
      gestoDuracion = 380;
      if (!saltando) {
        saltosRestantes = 1;
        saltando = false;
      }
      break;
    case GESTO_BOSTEZO:
      gestoDuracion = 1500;
      break;
    case GESTO_ESTIRAR:
      gestoDuracion = 1300;
      break;
    case GESTO_SONRISA:
      gestoDuracion = 1600;
      break;
    case GESTO_BRAZOS:
      gestoDuracion = 1400;
      break;
    case GESTO_HOJAS:
      gestoDuracion = 1200;
      break;
    case GESTO_BALANCEO:
    default:
      gestoDuracion = 1700;
      break;
  }
  if (Vida::estado().etapa == Vida::VEJEZ) gestoDuracion = gestoDuracion * 3 / 2;
  proximoGesto = ahora + gestoDuracion + esperaGesto();
  if (BITO_DEBUG) Serial.printf("Gesto %u\n", unsigned(gesto));
}

void aplicarVida(uint32_t ahora, Pose &p) {
  if (ahora - respiroDesde >= cicloRespiroMs) {
    respiroDesde = ahora;
    cicloRespiroMs = azarEntre(BITO_RESPIRO_MIN_MS, BITO_RESPIRO_MAX_MS);
    respiroAmp = 3.0f + float(esp_random() % 11) * 0.1f;
  }
  const float fase = float(ahora - respiroDesde) / float(cicloRespiroMs);
  const float respiracion = respiroAmp * sinf(fase * 2.f * float(M_PI));
  p.bodyDY += respiracion;
  p.squashY *= 1.f + respiracion * 0.012f;
  p.squashX *= 1.f - respiracion * 0.006f;

  if (ojosPuedenParpadear(p) && gesto != GESTO_BOSTEZO) {
    if (!parpadeando && plazoCumplido(ahora, proximoParpadeo)) {
      parpadeando = true;
      parpadeoDesde = ahora;
      parpadeoDuracion = azarEntre(BITO_PARPADEO_DUR_MIN_MS, BITO_PARPADEO_DUR_MAX_MS);
      if (parpadeosHechos == 0) dobleParpadeo = (esp_random() % 7) == 0;
    }
    if (parpadeando) {
      const uint32_t dt = ahora - parpadeoDesde;
      if (dt >= parpadeoDuracion) {
        parpadeando = false;
        ++parpadeosHechos;
        if (dobleParpadeo && parpadeosHechos == 1) {
          proximoParpadeo = ahora + 90;
        } else {
          parpadeosHechos = 0;
          dobleParpadeo = false;
          proximoParpadeo = ahora + azarEntre(BITO_PARPADEO_ESPERA_MIN_MS, BITO_PARPADEO_ESPERA_MAX_MS);
        }
      } else {
        const float u = float(dt) / float(parpadeoDuracion);
        const float cierre = u < 0.5f ? (u * 2.f) : (2.f - u * 2.f);
        p.ojoAbierto *= (1.f - cierre);
      }
    }
  } else {
    parpadeando = false;
    parpadeosHechos = 0;
  }

  const bool ocupado = animo.activo() || enTransicion || saltando || saltosRestantes > 0 || gesto != GESTO_NADA ||
                       reaccion != REACCION_NADA || toqueAbajoAntes || juego.activo() || bano.activo() || momento.activo() || enEscena() || ocupacion.ocupado() || ocupacion.vueltas || hambriento();
  if (!ocupado && emocion != MUY_TRISTE && plazoCumplido(ahora, proximaCuriosidad)) {
    elegirCuriosidad(ahora);
  }
  if (curiosidad != CUR_NADA && ahora - curiosidadDesde >= curiosidadDuracion) {
    curiosidad = CUR_NADA;
    miradaPedidoX = 0.f;
    miradaPedidoY = 0.f;
    tiltPedido = 0.f;
  }
  if (emocion == MUY_TRISTE || emocion == MUY_CONTENTO) {
    miradaPedidoX = 0.f;
    miradaPedidoY = 0.f;
    tiltPedido = 0.f;
  }

  miradaActualX = lerpf(miradaActualX, miradaPedidoX, 0.16f);
  miradaActualY = lerpf(miradaActualY, miradaPedidoY, 0.16f);
  tiltActual = lerpf(tiltActual, tiltPedido, 0.12f);
  p.miradaX += miradaActualX;
  p.miradaY += miradaActualY;
  p.bodyDX += tiltActual;
  hojaVaiven = lerpf(hojaVaiven, miradaActualX * 0.7f + tiltActual * 0.4f, 0.08f);
  p.hojaVaiven = hojaVaiven;

  if (!ocupado && emocion != MUY_TRISTE && plazoCumplido(ahora, proximoGesto)) {
    elegirGesto(ahora);
  }
  if (gesto != GESTO_NADA) {
    const uint32_t dt = ahora - gestoDesde;
    if (dt >= gestoDuracion) {
      gesto = GESTO_NADA;
    } else {
      const float u = float(dt) / float(gestoDuracion);
      const float onda = sinf(u * float(M_PI));
      switch (gesto) {
        case GESTO_BRAZOS:
          p.brazo += 0.55f * sinf(u * 4.f * float(M_PI));
          break;
        case GESTO_HOJAS:
          p.hojaAgite = 8.f * sinf(u * 6.f * float(M_PI));
          break;
        case GESTO_BALANCEO:
          p.bodyDX += 5.5f * sinf(u * 2.f * float(M_PI));
          p.hojaVaiven += 3.4f * sinf(u * 2.f * float(M_PI) - 0.6f);
          if (Vida::estado().etapa == Vida::NINEZ) {
            // Un traspié corto: levanta los brazos y se endereza.
            const float paso = onda * sinf(u * 5.f * float(M_PI));
            p.bodyDX += 5.f * paso;
            p.bodyDY += 3.f * fabsf(paso);
            p.brazo += .55f * onda;
          }
          break;
        case GESTO_ESTIRAR:
          p.squashY *= 1.f + 0.10f * onda;
          p.squashX *= 1.f - 0.05f * onda;
          p.bodyDY -= 4.f * onda;
          p.brazo += 0.40f * onda;
          break;
        case GESTO_BOSTEZO:
          if (ojosPuedenParpadear(p)) p.ojoAbierto *= lerpf(1.f, 0.18f, onda);
          p.bocaAbierta = onda;
          p.bocaAncho = lerpf(p.bocaAncho, 26.f, onda);
          p.lengua = 0.f;
          p.bodyDY -= 1.2f * onda;
          break;
        case GESTO_SONRISA:
          p.bocaCurva = clampf(p.bocaCurva + 0.35f * onda, -1.f, 1.f);
          p.bocaAncho = lerpf(p.bocaAncho, 38.f, onda);
          break;
        case GESTO_SALTO:
        case GESTO_NADA:
        default:
          break;
      }
    }
  }
}

Pose poseDormida(uint32_t tiempo) {
  Pose p = poseBase();
  const float aire = sinf(float(tiempo % 5600) * 2.f * float(M_PI) / 5600.f);
  p.ojoAbierto = 0.f;
  p.bocaAncho = 19.f;
  p.bocaCurva = 0.38f;
  p.bodyDY = 4.f + 1.6f * aire;
  p.squashX = 1.04f + aire * 0.008f;
  p.squashY = 0.94f - aire * 0.015f;
  p.hojaCaida = 0.95f + aire * 0.05f;
  p.brazo = -0.7f;
  return p;
}

void aplicarRutina(uint32_t ahora, Pose &p) {
  const uint32_t dt = ahora - descanso.desde;
  const uint32_t regreso = descanso.regresoMs(ahora);
  if (regreso) {
    // Últimos cinco segundos: cabeceo, bostezo y reposo con los ojos cerrados.
    const float ms = float(regreso);
    const float cabeceo = suave(ms / 700.f) * (1.f - suave((ms - 700.f) / 550.f));
    const float bostezo = suave((ms - 750.f) / 700.f) * (1.f - suave((ms - 1650.f) / 800.f));
    p.bodyDY += 4.f * cabeceo - 2.f * bostezo;
    p.miradaY += 3.f * cabeceo;
    p.ojoAbierto *= (1.f - 0.85f * cabeceo) * (1.f - 0.9f * bostezo);
    p.hojaCaida = lerpf(p.hojaCaida, 0.85f, suave(ms / 1800.f));
    p.bocaAncho = lerpf(p.bocaAncho, 21.f, bostezo);
    p.bocaAbierta = bostezo;
    p.lengua = 0.f;
    p = mezclar(p, poseDormida(regreso), suave((ms - 1700.f) / 1100.f));
    return;
  }
  if (reaccion != REACCION_NADA || saltando || enTransicion) return;
  if (descanso.despertando) {
    const float t = float(dt) / Descanso::DESPERTAR_MS;
    const float estirar = sinf(float(M_PI) * t);
    p = mezclar(poseDormida(0), p, suave((t - 0.12f) / 0.82f));
    p.brazo += 1.12f * estirar;
    p.bodyDY -= 5.f * estirar;
    p.squashY += 0.1f * estirar;
  } else if (descanso.etapa == Descanso::SOMNOLENCIA && p.llanto < 0.1f) {
    const float fase = float(dt % 18000);
    const float cabeceo = suave((fase - 5000) / 1800) * (1.f - suave((fase - 7600) / 900));
    p.ojoAbierto *= 0.78f * (1.f - cabeceo);
    p.bodyDY += 4.f * cabeceo;
    p.miradaY += 3.f * cabeceo;
    p.hojaCaida = lerpf(p.hojaCaida, 1.f, 0.45f + 0.5f * cabeceo);
  }
}

// Con hambre total no canta, juega, lee ni pasea. Solo come, duerme y contesta.
bool hambriento() {
  return Vida::estado().etapa != Vida::HUEVO && porcentajeHambre() >= BITO_HAMBRE_LLANTO;
}

// Mientras llora, cada tanto dice por qué.
void atenderHambre(uint32_t ahora) {
  if (!hambriento()) {
    quejaHambre = 0;
    return;
  }
  cancionPendiente = false;
  if (reaccion == REACCION_CARICIA || reaccion == REACCION_COSQUILLAS) consoladoHasta = ahora + BITO_CONSUELO_MS;
  if (humorLlanto < 0.5f || mensajes.actual || menu.abierto || enEscena()) return;
  if (quejaHambre && !plazoCumplido(ahora, quejaHambre)) return;
  mensajes.pedirExacta(FRASE_HAMBRE, ahora, Carga::visible(), 6000);
  quejaHambre = ahora + BITO_QUEJA_MS;
  if (!quejaHambre) quejaHambre = 1;
}

bool estaSolo() {
  return compania.enVigilia && compania.sinContacto(Vida::estado().actividadMs) >= BITO_SOLO_MS;
}

// La cara de fondo: enojado con mucha hambre, triste si nadie lo toca hace rato.
// No cambia lo que hace, y cualquier escena o mimo la tapa.
void aplicarHumor(uint32_t ahora, Pose &p) {
  const bool llora = hambriento();
  const bool tapa = descanso.dormido() || descanso.despertando || descanso.cabeceando ||
                    (descanso.etapa == Descanso::SOMNOLENCIA && !llora) || Vida::estado().etapa == Vida::HUEVO ||
                    nacimiento.presentando || crecimiento.activo || Bateria::baja() || modoDemo ||
                    reaccion != REACCION_NADA || juego.activo() || bano.activo() || momento.activo() || enEscena() ||
                    ocupacion.leyendo() || Merienda::escena().fase == Merienda::COMIDA || paseo.enRegreso(ahora) ||
                    (celebraCargaHasta && ahora < celebraCargaHasta);
  // Consolado queda triste, sin lágrimas, un rato.
  const bool consolado = consoladoHasta && !plazoCumplido(ahora, consoladoHasta);
  const bool llanto = !tapa && llora && !consolado;
  const bool hambre = !tapa && !llora && porcentajeHambre() > BITO_HAMBRE_ENOJO;
  const bool solo = !tapa && !hambre && !llanto && (llora || estaSolo());
  humorEnojo += ((hambre ? 1.f : 0.f) - humorEnojo) * 0.08f;
  humorTriste += ((solo ? 1.f : 0.f) - humorTriste) * 0.08f;
  // Un mimo o una escena cambian la cara en el momento.
  if (tapa) humorEnojo *= 0.6f, humorTriste *= 0.6f, humorLlanto *= 0.6f;
  humorLlanto += ((llanto ? 1.f : 0.f) - humorLlanto) * 0.08f;
  // Las lágrimas paran apenas algo lo consuela o lo distrae.
  static bool lagrimas = false;
  const bool caen = llanto && humorLlanto > 0.5f;
  if (caen && !generarGotas) llantoDesde = ahora;
  if (caen || lagrimas) generarGotas = caen;
  lagrimas = caen;
  if (humorLlanto > 0.02f) {
    Pose q = poseDe(MUY_TRISTE);
    q.bodyDX = p.bodyDX;
    q.hojaVaiven = p.hojaVaiven;
    q.bodyDY += 1.4f * sinf(float(ahora) * 0.018f);
    q.bocaAbierta += 0.08f * sinf(float(ahora) * 0.03f);
    p = mezclar(p, q, humorLlanto);
  }
  const float e = humorEnojo < 0.02f ? 0.f : humorEnojo, t = humorTriste < 0.02f ? 0.f : humorTriste;
  if (e + t <= 0.f) return;
  const float u = fminf(1.f, e + t), calla = 1.f - clampf(p.canto, 0.f, 1.f);
  p.ojoFeliz *= 1.f - u;
  p.cejaPlana *= 1.f - u;
  p.cejaTriste = lerpf(p.cejaTriste * (1.f - u), 0.8f, t);
  p.brilloHumedo = fmaxf(p.brilloHumedo * (1.f - e), t);
  p.enojo = fmaxf(p.enojo, 0.9f * e);
  p.rubor = fmaxf(p.rubor, 0.6f * e);
  p.ojoAbierto *= 1.f - 0.15f * e;
  p.hojaCaida = lerpf(p.hojaCaida, 0.7f, t);
  p.brazo = lerpf(p.brazo, e > t ? -0.35f : -0.8f, u);
  p.bocaCurva = lerpf(p.bocaCurva, e > t ? -0.9f : -0.75f, u * calla);
  p.bocaAncho = lerpf(p.bocaAncho, e > t ? 21.f : 27.f, u * calla);
}

void actualizarAnimo(uint32_t ahora) {
  const bool anterior = animo.activo();
  const bool prioridad = Vida::estado().etapa < Vida::JUVENTUD ||
                         descanso.etapa == Descanso::NOCHE || descanso.etapa == Descanso::SOMNOLENCIA ||
                         Bateria::baja() || hambriento() || emocion == MUY_TRISTE || modoDemo || BITO_DEBUG_EXPRESSIONS;
  const bool pausa = editor.abierto() || descanso.despertando || toqueAbajoAntes ||
                     reaccion != REACCION_NADA || enTransicion || saltando || saltosRestantes;
  const bool libre = !mensajes.actual && gesto == GESTO_NADA && curiosidad == CUR_NADA &&
                     !digitalRead(BITO_PA_CTRL) && !juego.activo() && !bano.activo() && !momento.activo() &&
                     !enEscena() && !ocupacion.leyendo();
  if (prioridad) ensayoPensativo = false;
  animo.solo = estaSolo();
  if (ensayoPensativo && !pausa && libre) {
    animo.pensar(ahora, BITO_TRISTE_MIN_MS);
    ensayoPensativo = false;
  } else {
    animo.actualizar(ahora, prioridad, pausa, libre, azarEntre);
  }
  if (anterior && !animo.activo()) {
    proximaCuriosidad = ahora + esperaCuriosidad();
    proximoGesto = ahora + esperaGesto();
  }
}

Pose poseAnimo() {
  const Pose base = poseDe(emocion);
  juegoHoja = 0.f;
  if (!animo.activo()) return base;
  const float ms = float(animo.transcurrido);
  const bool vuelve = animo.fase == Animo::RECUPERA;
  const float peso = vuelve ? 1.f - suave(ms / BITO_RECUPERAR_MS) : suave(ms / 1200.f);
  Pose p = poseDe(animo.visible(emocion));
  if (animo.gesto() == Animo::EXPLORA) {
    const float recorrido = vuelve ? BITO_EXPLORAR_MS + ms : ms;
    p.miradaX = 6.f * sinf(recorrido * 0.0009f);
    p.bodyDX = p.miradaX * 0.75f;
    p.miradaY = -3.f;
    p.brazo = 0.22f;
  } else {
    Pose pensando = poseDe(SERIO);
    pensando.miradaY = 5.f;
    pensando.miradaX = -3.f;
    pensando.hojaCaida = 0.24f;
    pensando.cejaPlana = 0.f;
    pensando.bocaCurva = 0.18f;
    if (animo.gesto() == Animo::PIENSA) {
      p = pensando;
      if (!vuelve) juegoHoja = 7.f * peso * suave((BITO_PENSATIVO_MS - ms) / 1700.f) *
                               sinf(ms * 0.004f) * (0.5f + 0.5f * sinf(ms * 0.001f));
    } else if (!vuelve) {
      return mezclar(pensando, p, suave(ms / 2400.f));
    }
  }
  return mezclar(base, p, peso);
}

void aplicarMerienda(uint32_t ahora, Pose &p) {
  const Merienda::Escena &m = Merienda::escena();
  if (m.fase == Merienda::CALMA || reaccion != REACCION_NADA) return;
  const uint32_t dt = ahora - m.desde;
  if (m.fase == Merienda::INDICIO) {
    const float u = suave(float(dt) / 400.f) * (1.f - suave((float(dt) - 1500.f) / 500.f));
    p.miradaY += 5.f * u;
    p.brazo = lerpf(p.brazo, -0.15f, u);
    p.hojaCaida += 0.12f * u;
    if ((dt / 700) & 1) p.hojaAgite += 2.4f * u;
  } else if (m.fase == Merienda::CRECE || m.fase == Merienda::ESPERA) {
    // La mira al aparecer y cada tanto. Entre medio sigue con lo suyo.
    const float ms = float(dt % 9000);
    const float u = suave(ms / 400.f) * (1.f - suave((ms - 3000.f) / 500.f));
    int x, y, radio;
    m.fruta(ahora, x, y, radio);
    p.miradaX = lerpf(p.miradaX, 6.f, u);
    p.miradaY = lerpf(p.miradaY, clampf(float(y - 150) * 0.05f, -4.f, 4.f), u);
    p.brazoDer = 0.2f * u;
    p.hojaAgite += 1.2f * u;
  } else if (m.fase == Merienda::COMIDA) {
    const float u = suave(float(dt) / float(Merienda::ACERCAR_MS));
    p.brazo = 0.55f * u;
    p.miradaY = 3.f;
    if (dt >= Merienda::ACERCAR_MS) {
      p.ojoAbierto = 0.f;
      p.bocaCurva = 0.95f;
      p.bocaAbierta = dt < Merienda::ACERCAR_MS + 1500 ? 0.55f : 0.f;
    }
  }
}

// Pasea, se entretiene o lee. Va después del ánimo y antes de las escenas.
void aplicarOcupacion(uint32_t ahora, Pose &p) {
  if (reaccion != REACCION_NADA) return;
  if (ocupacion.caminando()) {
    // Un pie y el otro, con el cuerpo que acompaña y la mirada adelante.
    const float hacia = ocupacion.destino > ocupacion.x ? 1.f : -1.f;
    const float fase = float(ahora % (Ocupacion::PASO_MS * 2)) / float(Ocupacion::PASO_MS);
    const float onda = sinf(fase * float(M_PI));
    p.pisoton = onda > 0.f ? onda * 0.75f : 0.f;
    p.pisotonIzq = onda < 0.f ? -onda * 0.75f : 0.f;
    p.bodyDY -= 4.f * fabsf(onda);
    p.bodyDX += 2.6f * onda;
    p.miradaX = lerpf(p.miradaX, 6.f * hacia, 0.9f);
    p.hojaVaiven -= 3.f * hacia;
    p.brazo = lerpf(p.brazo, 0.12f + 0.16f * onda, 0.8f);
    p.brazoDer = -0.32f * onda;
    return;
  }
  if (ocupacion.leyendo()) {
    const float u = ocupacion.abierto(ahora);
    const float ms = float(ahora - ocupacion.leeDesde);
    // Lee de su izquierda a su derecha: para nosotros, de derecha a izquierda.
    const float renglon = float(uint32_t(ms) % 2700) / 2700.f;
    const float barre = renglon < 0.88f ? 1.f - 2.f * renglon / 0.88f : -1.f + 2.f * suave((renglon - 0.88f) / 0.12f);
    p.ojoFeliz = p.ojoLlanto = p.llanto = 0.f;
    p.miradaX = lerpf(p.miradaX, ocupacion.lectura == Ocupacion::LEE ? 5.5f * barre : 0.f, u);
    p.miradaY = lerpf(p.miradaY, 4.5f, u);
    p.brazo = lerpf(p.brazo, 0.05f, u);
    p.hojaCaida = lerpf(p.hojaCaida, 0.15f, u);
    p.ojoAbierto *= 1.f - 0.14f * u;
    // Lee en voz alta: el cuerpo acompaña las sílabas del comienzo.
    const float voz = float(ahora - ocupacion.versoDesde);
    if (ocupacion.versoDesde && voz < 2600.f && ocupacion.lectura == Ocupacion::LEE) {
      const float k = suave(voz / 200.f) * suave((2600.f - voz) / 400.f);
      p.bodyDY -= 2.6f * fabsf(sinf(voz * 0.0105f)) * k;
      p.hojaAgite += 2.4f * sinf(voz * 0.021f) * k;
    }
    if (ocupacion.pausa != Ocupacion::LEYENDO) {
      const float dt = float(ahora - ocupacion.pausaDesde);
      const float k = suave(dt / 250.f) * suave((float(Ocupacion::PAUSA_MS) - dt) / 300.f);
      if (ocupacion.pausa == Ocupacion::SE_ASOMBRA) {
        p.asombro = 0.9f * k;
        p.ojoAbierto = 1.f;
        p.miradaX *= 1.f - k;
        p.hojaAgite += 3.f * k * sinf(dt * 0.02f);
        p.hojaCaida *= 1.f - k;
        if (dt < 380.f) p.bodyDY -= 7.f * sinf(dt / 380.f * float(M_PI));
      } else if (ocupacion.pausa == Ocupacion::SE_RIE) {
        p.ojoFeliz = k > 0.4f ? 1.f : 0.f;
        p.ojoAbierto = 1.f;
        p.bodyDY += 2.2f * sinf(dt * 0.024f) * k;
        p.hojaAgite += 3.f * sinf(dt * 0.024f) * k;
      } else if (ocupacion.pausa == Ocupacion::BOSTEZA) {
        p.ojoAbierto *= 1.f - 0.9f * k;
        p.bodyDY -= 5.f * k;
        p.squashY *= 1.f + 0.03f * k;
        p.hojaCaida = lerpf(p.hojaCaida, 0.7f, k);
      } else {
        // Espía por encima del libro.
        p.miradaX *= 1.f - k;
        p.miradaY = lerpf(p.miradaY, -1.f, k);
        p.ojoAbierto = lerpf(p.ojoAbierto, 1.f, k);
        p.bodyDY -= 4.f * k;
      }
    }
    return;
  }
  if (ocupacion.accion == Ocupacion::NADA || ocupacion.accion == Ocupacion::CAMINA) return;
  const float ms = float(ahora - ocupacion.desde);
  const float u = suave(ms / 600.f) * suave((float(ocupacion.dura) - ms) / 600.f);
  const float lado = float(ocupacion.lado);
  if (ocupacion.accion == Ocupacion::ASOMA) {
    // Estira el cuerpo hacia afuera de la pantalla y espía.
    const float vaiven = sinf(ms * 0.0022f);
    p.bodyDX += lado * (13.f + 3.f * vaiven) * u;
    p.miradaX = lerpf(p.miradaX, 7.f * lado, u);
    p.miradaY = lerpf(p.miradaY, -1.5f * vaiven, u);
    p.asombro = 0.3f * u;
    p.hojaVaiven += 5.f * lado * u;
    if (lado > 0.f) p.pisotonIzq = 0.6f * u;
    else p.pisoton = 0.6f * u;
  } else if (ocupacion.accion == Ocupacion::HAMACA) {
    // Se mece de un pie al otro, como con una música en la cabeza.
    const float onda = sinf(ms * 2.f * float(M_PI) / 1900.f);
    p.bodyDX += 8.f * onda * u;
    p.hojaVaiven += 5.f * sinf(ms * 2.f * float(M_PI) / 1900.f - 0.7f) * u;
    p.pisoton = fmaxf(0.f, -onda - 0.3f) * 0.7f * u;
    p.pisotonIzq = fmaxf(0.f, onda - 0.3f) * 0.7f * u;
    p.brazo = lerpf(p.brazo, 0.22f + 0.1f * onda, u);
    p.brazoDer = -0.2f * onda * u;
    p.miradaX += 2.5f * onda * u;
  } else if (ocupacion.accion == Ocupacion::ZAPATEA) {
    // Marca el compás con un pie y la cabeza: tres golpes y un silencio.
    const float compas = float(uint32_t(ms) % 2200);
    const float golpe = compas < 1650.f ? fabsf(sinf(compas * float(M_PI) / 550.f)) : 0.f;
    if (lado > 0.f) p.pisoton = golpe * u;
    else p.pisotonIzq = golpe * u;
    p.bodyDY += 2.4f * golpe * u;
    p.hojaAgite += 2.5f * golpe * u;
    p.miradaX += 2.f * lado * u;
    p.bocaCurva = lerpf(p.bocaCurva, 1.f, 0.6f * u);
  } else if (ocupacion.accion == Ocupacion::MIRA) {
    // Sigue algo que solo él ve. Con una planta al lado, la mira a ella.
    if (Merienda::escena().frutaVisible()) {
      p.miradaX = lerpf(p.miradaX, 6.5f, u);
      p.miradaY = lerpf(p.miradaY, 2.f * sinf(ms * 0.0016f), u);
      p.bodyDX += 5.f * u;
      p.asombro = 0.2f * u;
    } else {
      p.miradaX = lerpf(p.miradaX, 6.f * sinf(ms * 0.0017f) * lado, u);
      p.miradaY = lerpf(p.miradaY, -3.5f + 2.f * sinf(ms * 0.0041f), u);
      p.bodyDX += 4.f * sinf(ms * 0.0017f - 0.4f) * lado * u;
      p.hojaVaiven += 3.f * sinf(ms * 0.0017f) * lado * u;
    }
  } else if (ocupacion.accion == Ocupacion::ESTIRA) {
    const float t = ms / float(ocupacion.dura), sube = sinf(clampf(t, 0.f, 1.f) * float(M_PI));
    p.brazo = lerpf(p.brazo, 1.f, sube);
    p.squashY *= 1.f + 0.05f * sube;
    p.squashX *= 1.f - 0.03f * sube;
    p.bodyDY -= 5.f * sube;
    p.ojoAbierto *= 1.f - 0.95f * suave((sube - 0.45f) / 0.3f);
    p.hojaCaida *= 1.f - sube;
  }
}

// Alcance del paseo: grande casi llena la pantalla.
float topePaseo() { return lerpf(52.f, 32.f, clampf((float(crecimiento.escala) - 75.f) / 25.f, 0.f, 1.f)); }

void atenderOcupacion(uint32_t ahora, bool vigilia) {
  // Una escena que usa el centro lo trae caminando.
  const bool escena = juego.activo() || bano.activo() || enEscena() || crecimiento.activo;
  const bool planta = Merienda::escena().frutaVisible();
  if ((escena || planta || hambriento()) && !regalo.activo() && fabsf(ocupacion.destino) > 0.1f) ocupacion.irAlCentro();
  const Emocion visible = animo.visible(emocion);
  const bool base = vigilia && !hambriento() && !descanso.cabeceando && !descanso.despertando && !saludoPendiente &&
                    !Bateria::baja() && !modoDemo && !momento.activo() && !juegoPendienteToque &&
                    reaccion == REACCION_NADA && !toqueAbajoAntes && !enTransicion && !saltando &&
                    !saltosRestantes && !animo.activo() &&
                    ((visible != TRISTE && visible != MUY_TRISTE) || ocupacion.vueltas);
  const bool libre = base && !escena && gesto == GESTO_NADA && curiosidad == CUR_NADA &&
                     (descanso.etapa != Descanso::SOMNOLENCIA || ocupacion.vueltas) && Merienda::escena().fase != Merienda::COMIDA;
  // Un dedo encima lo detiene donde esté, salvo que lo llame una escena.
  if ((toqueAbajoAntes || reaccion != REACCION_NADA) && !escena && !planta && ocupacion.caminando())
    ocupacion.frenar(ahora, azarEntre);
  ocupacion.actualizar(ahora, libre, planta, topePaseo(), azarEntre);

  if (!ocupacion.libroProgramado)
    ocupacion.programarLibro(ahora, BITO_LIBRO_PRIMERO_MIN_MS, BITO_LIBRO_PRIMERO_MAX_MS, azarEntre);
  if (ocupacion.leyendo()) {
    // El baño no espera, y una pena o la batería tampoco.
    const bool leReclama = !bano.hecho && bano.momento >= 0 && segundosLocales >= bano.momento;
    if (leReclama || hambriento() || Bateria::baja() || (descanso.etapa == Descanso::SOMNOLENCIA && !ocupacion.pedido) ||
        visible == MUY_TRISTE)
      ocupacion.cerrarLibro(ahora);
    leerVersos(ahora);
    if (ocupacion.leer(ahora, azarEntre)) {
      if (ocupacion.terminado) mensajes.pedirExacta(FRASE_CUENTO, ahora, Carga::visible(), 8000);
      ocupacion.programarLibro(ahora, BITO_LIBRO_MIN_MS, BITO_LIBRO_MAX_MS, azarEntre);
      // Después de estar sentado un rato, tiene ganas de jugar.
      juego.programar(ahora, BITO_JUEGO_MIN_MS / 8, BITO_JUEGO_MIN_MS / 3);
      proximaCuriosidad = ahora + esperaCuriosidad();
      proximoGesto = ahora + esperaGesto();
    }
    return;
  }
  if (BITO_LIBRO && ocupacion.venceLibro(ahora) && libre && !descanso.velada && !ocupacion.caminando() && !ocupacion.vueltas && !mensajes.actual &&
      !cancionPendiente && Merienda::escena().fase == Merienda::CALMA)
    abrirLibro(ahora);
}

bool inventarVerso() {
  return versos.inventar(azarEntre, [](const char *t) { return mensajes.cabe(t, Carga::visible()); });
}

// Lee en voz alta: un trino con la primera frase y las demás en silencio.
void leerVersos(uint32_t ahora) {
  if (mensajes.actual == &fraseVerso) {
    if (ocupacion.lectura != Ocupacion::LEE) mensajes.ocultar(ahora, azarEntre);
    // Una de cada cuatro le da risa, o te mira para ver si te gustó.
    else if (!ocupacion.comentado && ahora - ocupacion.versoDesde > 5000) {
      ocupacion.comentado = true;
      if (azarEntre(1, 4) == 1) ocupacion.comentar(ahora, azarEntre(0, 1) ? Ocupacion::SE_RIE : Ocupacion::TE_MIRA);
    }
    return;
  }
  if (!BITO_VERSOS || ocupacion.lectura != Ocupacion::LEE || mensajes.actual ||
      !plazoCumplido(ahora, ocupacion.versoProximo) || digitalRead(BITO_PA_CTRL))
    return;
  // Si ya debía una canción, primero canta y después sigue leyendo.
  if (ocupacion.versos && sonidoPermitido && !descanso.velada && compania.venceCanto(ahora)) return;
  if (!inventarVerso() || !mensajes.pedirExacta(fraseVerso, ahora, Carga::visible(), BITO_VERSO_DURA_MS)) return;
  ocupacion.versoDesde = ahora;
  ocupacion.comentado = false;
  ocupacion.versoProximo = ahora + BITO_VERSO_DURA_MS + BITO_VERSO_PAUSA_MS;
  if (!ocupacion.versos && sonidoPermitido && !Bateria::baja()) AudioBito::cantar(CHIRP_HAPPY);
  ++ocupacion.versos;
  ++cantidadVersos;
}

void abrirLibro(uint32_t ahora) {
  ocupacion.abrirLibro(ahora, azarEntre);
  curiosidad = CUR_NADA;
  miradaPedidoX = miradaPedidoY = tiltPedido = 0.f;
  ++cantidadLibros;
  Diario::libro();
}

// Lugar de las manos en pantalla, para sostener el regalo.
void manosDe(const Pose &p, float &x, float &y) {
  const float e = float(crecimiento.escala) / 100.f;
  x = float(BITO_CENTER_X + lienzo->correVisible) + p.bodyDX * e;
  y = float(BITO_SOMBRA_Y) - (float(BITO_SOMBRA_Y) - bitoY(182.f, p.bodyDY)) * e;
}

// Lo ve caer, se inclina, lo recibe y festeja. Va después de la tormenta.
void aplicarRegalo(uint32_t ahora, Pose &p) {
  if (!regalo.activo()) return;
  const float ms = float(ahora - regalo.desde);
  float mx, my, x, y, giro, talla;
  manosDe(p, mx, my);
  regalo.lugar(ahora, mx, my, x, y, giro, talla);
  p.ojoFeliz = p.ojoLlanto = p.llanto = p.cejaTriste = p.cejaPlana = p.brilloHumedo = 0.f;
  p.enojo = p.pisoton = p.pisotonIzq = p.rubor = 0.f;
  p.bocaAbierta = p.lengua = 0.f;
  p.ojoAbierto = fmaxf(p.ojoAbierto, 0.2f);
  p.bocaCurva = 0.8f;
  p.bocaAncho = 28.f;
  if (regalo.fase <= Regalos::TIEMBLA) {
    // La mirada sigue el rebote y después espera a ver qué pasa.
    p.miradaX = clampf((x - mx) / 11.f, -7.f, 7.f);
    p.miradaY = clampf((y - 130.f) / 16.f, -6.f, 5.f);
    p.asombro = regalo.fase == Regalos::CAE ? 0.8f * suave(ms / 250.f) : 0.5f;
    p.hojaAgite += 2.5f * sinf(ms * 0.02f);
    p.brazo = 0.2f;
    if (regalo.fase == Regalos::CAE) {
      p.bocaAbierta = 0.4f;
      p.bocaAncho = 17.f;
    } else p.bodyDX += 5.f * suave(ms / 300.f);
  } else if (regalo.fase == Regalos::ABRE) {
    // ¡Sorpresa! Un saltito y los brazos listos.
    if (ms < 420.f) p.bodyDY -= 9.f * sinf(ms / 420.f * float(M_PI));
    p.miradaX = clampf((x - mx) / 11.f, -7.f, 7.f);
    p.miradaY = clampf((y - 150.f) / 14.f, -5.f, 3.f);
    p.brazo = 0.55f;
    p.asombro = 0.9f * (1.f - suave((ms - 600.f) / 400.f));
    if (ms < 600.f) {
      p.bocaAbierta = 0.45f;
      p.bocaAncho = 19.f;
    }
  } else {
    // Lo muestra contento, con saltitos al principio.
    const float cierra = regalo.fase == Regalos::GUARDA ? 1.f - suave(ms / float(Regalos::GUARDA_MS)) : 1.f;
    const float salto = regalo.fase == Regalos::MUESTRA && ms < 1500.f ? fabsf(sinf(ms * float(M_PI) / 500.f)) : 0.f;
    p.bodyDY -= 13.f * salto;
    p.sombra *= 1.f - 0.2f * salto;
    p.brazo = 0.18f + 0.62f * cierra + 0.08f * sinf(ms * 0.012f);
    p.hojaAgite += 3.f * sinf(ms * 0.014f) * cierra;
    p.hojaCaida = 0.f;
    p.ojoFeliz = 1.f;
    p.ojoAbierto = 1.f;
    p.rubor = 0.35f * cierra;
    p.bocaCurva = 1.f;
    p.bocaAncho = 40.f;
    p.miradaX = p.miradaY = 0.f;
  }
}

// Cuenta el botón «+» y hace caer el regalo apenas BITO puede recibirlo.
void atenderRegalo(uint32_t ahora, bool vigilia) {
  const bool puede = BITO_REGALOS && !editor.abierto() && vigilia;
  const bool mas = digitalRead(BOTON_MAS) == LOW, menos = digitalRead(BOTON_MENOS) == LOW;
  if (pulsador.medir(ahora, mas, menos, puede)) apretarMas(ahora);
  // De noche, dormido o recién sacudido, lo mide atenderNoche().
  if ((descanso.etapa != Descanso::NOCHE || descanso.velada) && pulsaMenos.medir(ahora, menos, mas, puede))
    apretarMenos(ahora);
  if (!puede) menu.cerrar();
  menu.actualizar(ahora);
  if (!vigilia) {
    pedido = Menu::NADA;
    regalo.olvidar();
    return;
  }
  if (regalo.activo()) {
    const Regalos::Suceso s = regalo.actualizar(ahora);
    const bool suena = sonidoPermitido && !Bateria::baja();
    if (s == Regalos::TOCA_PISO && suena) AudioBito::cantar(CHIRP_CURIOUS, true);
    if (s == Regalos::SE_ABRE && suena) AudioBito::cantar(AVISO_MACETA, true);
    if (s == Regalos::AGRADECE) {
      ajustarFelicidad(BITO_FELICIDAD_REGALO);
      Diario::regalo();
      // Cuenta como una visita: la alegría dura lo mismo que después de un mimo.
      ultimaInteraccion = ultimoPasoRegreso = ahora;
      if (puedeEventoFeliz(ahora)) {
        ultimoEventoFeliz = ahora;
        Vida::cuidado();
      }
      mensajes.pedirExacta(FRASE_GRACIAS, ahora, Carga::visible(), Regalos::MUESTRA_MS);
      if (suena) AudioBito::cantar(CHIRP_HAPPY, true);
    }
    if (s == Regalos::GUARDADO && !regalo.pedidos && !tormenta.activa()) {
      programarJuego(ahora);
      proximaCuriosidad = ahora + esperaCuriosidad();
      proximoGesto = ahora + esperaGesto();
      proximoParpadeo = ahora + 400;
    }
    return;
  }
  if (!regalo.pedidos) return;
  // Lo que se puede cortar, se corta. Lo demás termina primero.
  if (menu.abierto || preguntar.activo || nave.activa() || bengala.activa()) return;
  if (ocupacion.leyendo()) return ocupacion.cerrarLibro(ahora);
  if (juego.activo()) juego.cancelar(ahora, false);
  juegoPendienteToque = false;
  if (juego.activo() || descanso.despertando || saludoPendiente || mensajes.actual == &FRASE_VOLVISTE ||
      bano.activo() || crecimiento.activo || Merienda::escena().fase == Merienda::COMIDA ||
      reaccion != REACCION_NADA || saltando || saltosRestantes || enTransicion)
    return;
  if (momento.activo()) momento.programar(ahora, azarEntre);
  if (animo.activo()) animo.programar(ahora, azarEntre);
  gesto = GESTO_NADA;
  curiosidad = CUR_NADA;
  miradaPedidoX = miradaPedidoY = tiltPedido = 0.f;
  mensajes.ocultar(ahora, azarEntre);
  ocupacion.frenar(ahora, azarEntre);
  // Cae a su derecha, sin salirse de la pantalla.
  const float e = float(crecimiento.escala) / 100.f;
  regalo.grande = 0.5f + 0.62f * e;
  regalo.empezar(ahora, clampf(120.f + float(lienzo->correVisible) + 74.f * e + 16.f, 168.f, 214.f), azarEntre);
}

// Sin menú, «+» es un regalo. Con el menú abierto, pasa a la siguiente opción.
void apretarMas(uint32_t ahora) {
  if (preguntar.activo) return preguntar.siguiente(ahora);
  if (nave.activa() || bengala.activa()) return;
  if (!menu.abierto) return pedirRegalo(ahora);
  menu.siguiente(ahora);
  if (sonidoPermitido) AudioBito::cantar(GOLPECITO);
}

// El menú anda a cualquier hora. De noche lo despierta sin que haga nada más
// por su cuenta, y al rato vuelve a dormirse.
void menuDeNoche(uint32_t ahora) {
  if (descanso.velar(ahora)) {
    cambiarRutina(ahora, false, true);
    consumirContacto = toqueAbajoAntes;
  }
  refrescoCompleto = true;
  menu.abrir(ahora);
}

void atenderNoche(uint32_t ahora) {
  if (editor.abierto() || Vida::estado().etapa == Vida::HUEVO || nacimiento.presentando) {
    if (descanso.etapa == Descanso::NOCHE && !descanso.velada) pulsaMenos.anular();
    return;
  }
  // Lo que se pidió desde el menú, o una respuesta en curso, lo mantiene despierto.
  descanso.ocupado = menu.abierto || nave.activa() || bengala.activa() || preguntar.activo || (juego.activo() && juegoPedido) || pedido != Menu::NADA || tormenta.activa() || regalo.activo() || regalo.pedidos ||
                     (bano.activo() && descanso.etapa != Descanso::DIA) || ocupacion.vueltas || (ocupacion.accion == Ocupacion::CAMINA && descanso.velada) ||
                     (ocupacion.leyendo() && (ocupacion.pedido || descanso.velada)) ||
                     (Merienda::escena().frutaVisible() && (descanso.velada || Merienda::escena().tardaMs != Merienda::CRECE_MS)) ||
                     (descanso.velada && (cancionPendiente || digitalRead(BITO_PA_CTRL) || reaccion != REACCION_NADA ||
                                          mensajes.actual || toqueAbajoAntes));
  if (descanso.etapa != Descanso::NOCHE) return;
  if (descanso.velada) {
    if (descanso.terminaVelada(ahora)) descanso.empezarCabeceo(ahora);
    return;
  }
  if (pulsaMenos.medir(ahora, digitalRead(BOTON_MENOS) == LOW, digitalRead(BOTON_MAS) == LOW, true)) menuDeNoche(ahora);
}

void apretarMenos(uint32_t ahora) {
  registrarContacto(ahora);
  if (preguntar.activo) return cerrarPreguntar(ahora);
  if (nave.activa() || bengala.activa()) return cerrarJuegos(ahora);
  if (menu.abierto) return menu.cerrar();
  menu.abrir(ahora);
  if (sonidoPermitido) AudioBito::cantar(GOLPECITO);
}

void pedirEvento(uint32_t ahora, Menu::Evento e) {
  compania.contacto(Vida::estado().actividadMs);
  if (e == Menu::REGALO) return pedirRegalo(ahora);
  // Con poca batería no canta, lee, juega ni empieza la tormenta.
  if (Bateria::baja() && e != Menu::PLANTA && e != Menu::PREGUNTAR && e != Menu::SIESTA && e != Menu::BANO) {
    mensajes.pedirExacta(FRASE_RECARGA, ahora, Carga::visible(), 6000);
    return;
  }
  // Con hambre total no tiene ganas de nada de eso.
  if (hambriento() && (e == Menu::CANTAR || e == Menu::JUGAR || e == Menu::LIBRO || e == Menu::TORMENTA ||
                       e == Menu::NAVE || e == Menu::ESTRELLITA)) {
    mensajes.pedirExacta(FRASE_HAMBRE, ahora, Carga::visible(), 6000);
    return;
  }
  pedido = e;
  pedidoDesde = ahora;
  if (bano.ausente()) golpearBano(ahora);
}

int porcentajeHambre() {
  const uint64_t h = Merienda::escena().hambre(Vida::estado().actividadMs) * 100 / Merienda::HAMBRE_MS;
  return h > 100 ? 100 : int(h);
}

void cerrarPreguntar(uint32_t ahora) {
  preguntar.cerrar();
  if (mensajes.actual == &frasePregunta) mensajes.ocultar(ahora, azarEntre);
}

// Arma la frase y el número de la respuesta que toca.
void responder() {
  const char *t = "";
  const auto &d = Diario::libreta();
  unidadPregunta = nullptr;
  valorPregunta = 0;
  switch (preguntar.ficha) {
    case Preguntar::NOMBRE: t = "¡Me llamo Bito!"; break;
    case Preguntar::HAMBRE:
      valorPregunta = porcentajeHambre();
      t = valorPregunta < 25 ? "No tengo hambre" : valorPregunta < 60 ? "Un poco de hambre"
          : valorPregunta < 90 ? "Tengo hambre" : "¡Qué hambre tengo!";
      break;
    case Preguntar::ENERGIA:
      if (Carga::visible() || Carga::detector().usb) {
        valorPregunta = Preguntar::CARGANDO;
        t = "¡Estoy cargando!";
      } else {
        valorPregunta = Preguntar::energia(Bateria::filtrada() ? Bateria::filtrada() : Bateria::milivoltios());
        t = valorPregunta >= 70 ? "¡Tengo energía!" : valorPregunta >= 30 ? "Mi energía está así" : "Tengo poca energía";
      }
      break;
    case Preguntar::FELICIDAD:
      valorPregunta = felicidad;
      t = felicidad >= 80 ? "¡Estoy muy contento!" : felicidad >= 55 ? "¡Estoy contento!"
          : felicidad >= 35 ? "Estoy tranquilo" : "Estoy un poco triste";
      break;
    case Preguntar::EDAD: {
      const auto &f = Vida::estado();
      const uint64_t ms = f.jovenInicial() || f.edadMs < Vida::NACER_MS ? f.edadMs : f.edadMs - Vida::NACER_MS;
      const bool dias = ms >= 86400000ULL;
      valorPregunta = int(ms / (dias ? 86400000ULL : 3600000ULL));
      unidadPregunta = dias ? (valorPregunta == 1 ? "día" : "días") : valorPregunta == 1 ? "hora" : "horas";
      snprintf(textoPregunta, sizeof(textoPregunta), "Tengo %d %s", valorPregunta, unidadPregunta);
      return;
    }
    case Preguntar::MIMOS:
      valorPregunta = int(d.mimos);
      unidadPregunta = valorPregunta == 1 ? "mimo" : "mimos";
      t = valorPregunta ? "¡Amo los mimos!" : "¿Me das un mimo?";
      break;
    case Preguntar::REGALOS:
      valorPregunta = int(d.regalos);
      unidadPregunta = valorPregunta == 1 ? "regalo" : "regalos";
      t = valorPregunta ? "¡Cuántos regalos!" : "¿Me das un regalo?";
      if (valorPregunta == 1) t = "¡Qué lindo regalo!";
      break;
    default: t = Preguntar::anuncio(preguntar.plan); break;
  }
  strlcpy(textoPregunta, t, sizeof(textoPregunta));
}

// Lo que puede hacer al terminar de contestar. Con la planta a la vista no se
// va ni la tapa: a lo sumo canta al lado.
Menu::Evento elegirDespedida() {
  Menu::Evento op[4];
  int n = 0;
  if (!Bateria::baja() && !hambriento()) {
    if (sonidoPermitido && AudioBito::disponible()) op[n++] = Menu::CANTAR;
    if (Merienda::escena().fase == Merienda::CALMA) {
      if (BITO_JUEGOS) op[n++] = Menu::JUGAR;
      op[n++] = Menu::LIBRO;
      op[n++] = Menu::CAMINAR;
    }
  }
  const Menu::Evento e = Preguntar::elegirPlan(op, n, ultimaDespedida, esp_random());
  if (e != Menu::NADA) ultimaDespedida = e;
  return e;
}

// Se llega acá al pasar la última pantalla. Con «-» no: ahí corta y nada más.
void terminarPreguntar(uint32_t ahora) {
  const bool cumple = preguntar.cumple;
  preguntar.cumple = false;
  cerrarPreguntar(ahora);
  if (cumple) pedirEvento(ahora, preguntar.plan);
}

void atenderPreguntar(uint32_t ahora) {
  if (!preguntar.activo) {
    // Un toque o «+» en la última pantalla también la termina.
    if (preguntar.cumple) terminarPreguntar(ahora);
    return;
  }
  // Si se duerme, se abre la hora o pasa algo más importante, termina.
  if (editor.abierto() || descanso.dormido() || Bateria::bloqueada()) return cerrarPreguntar(ahora);
  preguntar.actualizar(ahora);
  if (!preguntar.activo) return terminarPreguntar(ahora);
  if (preguntar.tecnica) {
    if (mensajes.actual == &frasePregunta) mensajes.ocultar(ahora, azarEntre);
    return;
  }
  if (preguntaVista == preguntar.cambios) return;
  preguntaVista = preguntar.cambios;
  responder();
  mensajes.pedirExacta(frasePregunta, ahora, false, 60000);
  if (sonidoPermitido && !Bateria::baja())
    AudioBito::cantar(preguntar.ficha == Preguntar::NOMBRE ? CHIRP_HAPPY
                      : preguntar.ficha == Preguntar::DESPEDIDA ? CHIRP_HAPPY : GOLPECITO, true);
}

// La cara acompaña cada respuesta.
void aplicarPreguntar(uint32_t ahora, Pose &p) {
  if (!preguntar.activo) return;
  const float ms = float(ahora - preguntar.desde), entra = suave(ms / 350.f);
  p.ojoFeliz = p.ojoLlanto = p.llanto = p.cejaTriste = p.cejaPlana = p.brilloHumedo = 0.f;
  p.enojo = p.pisoton = p.pisotonIzq = p.rubor = p.asombro = 0.f;
  p.bocaAbierta = p.lengua = 0.f;
  p.brazoDer = 0.f;
  p.miradaX = 5.5f * entra;
  p.miradaY = -2.5f * entra;
  p.bocaCurva = 0.9f;
  p.bocaAncho = 30.f;
  const int v = valorPregunta;
  if (preguntar.ficha == Preguntar::NOMBRE) {
    // Saluda con una mano.
    p.miradaX = p.miradaY = 0.f;
    p.brazo = 0.8f + 0.18f * sinf(ms * 0.014f);
    p.brazoDer = -0.75f - 0.18f * sinf(ms * 0.014f);
    p.bocaAncho = 38.f;
    p.hojaAgite += 2.5f * sinf(ms * 0.014f);
  } else if (preguntar.ficha == Preguntar::HAMBRE) {
    const float h = clampf((float(v) - 25.f) / 65.f, 0.f, 1.f);
    p.bocaCurva = lerpf(0.9f, -0.2f, h);
    p.bocaAncho = lerpf(30.f, 19.f, h);
    p.hojaCaida = lerpf(p.hojaCaida, 0.6f, h);
    // Pasado el límite se enoja, igual que en la pantalla de siempre.
    if (v >= BITO_HAMBRE_LLANTO) {
      p.ojoLlanto = p.llanto = 1.f;
      p.cejaTriste = entra;
      p.hojaCaida = 1.f;
      p.bocaCurva = -0.35f;
      p.bocaAbierta = 0.78f + 0.08f * sinf(ms * 0.03f);
      p.bocaAncho = 28.f;
      p.bodyDY += 1.4f * sinf(ms * 0.018f);
    } else if (v > BITO_HAMBRE_ENOJO) {
      p.enojo = 0.9f * entra;
      p.rubor = 0.6f * entra;
      p.hojaCaida = 0.f;
      p.bocaCurva = -0.9f;
      p.bocaAncho = 21.f;
    }
    // La panza le hace ruido.
    p.squashY *= 1.f + 0.014f * h * sinf(ms * 0.03f);
  } else if (preguntar.ficha == Preguntar::ENERGIA) {
    const float e = v == Preguntar::CARGANDO ? 1.f : clampf(float(v) / 70.f, 0.f, 1.f);
    // Con energía saca músculo. Con poca, se le caen los párpados.
    p.brazo = 0.1f + 0.75f * e * fabsf(sinf(ms * 0.0045f));
    p.ojoAbierto *= 0.55f + 0.45f * e;
    p.hojaCaida = lerpf(0.7f, p.hojaCaida, e);
    p.bocaCurva = lerpf(-0.1f, 1.f, e);
  } else if (preguntar.ficha == Preguntar::FELICIDAD && v < 35) {
    p.cejaTriste = 0.8f;
    p.bocaCurva = -0.6f;
    p.bocaAncho = 22.f;
    p.hojaCaida = 0.6f;
  } else if (preguntar.ficha == Preguntar::FELICIDAD || preguntar.ficha == Preguntar::MIMOS ||
             preguntar.ficha == Preguntar::REGALOS) {
    const float salto = ms < 1200.f ? fabsf(sinf(ms * float(M_PI) / 400.f)) : 0.f;
    p.bodyDY -= 12.f * salto;
    p.ojoFeliz = v >= 55 || preguntar.ficha != Preguntar::FELICIDAD ? 1.f : 0.f;
    p.ojoAbierto = 1.f;
    p.brazo = 0.55f + 0.25f * sinf(ms * 0.01f);
    p.bocaCurva = 1.f;
    p.bocaAncho = 40.f;
    if (preguntar.ficha == Preguntar::MIMOS) {
      p.rubor = 0.6f;
      p.brazo = 0.15f;
      p.bodyDX += 4.f * sinf(ms * 0.0035f);
    }
  } else if (preguntar.ficha == Preguntar::DESPEDIDA) {
    // Entusiasmado, a los saltitos.
    p.bodyDY -= 9.f * fabsf(sinf(ms * 0.0075f));
    p.asombro = 0.25f;
    p.brazo = 0.65f + 0.2f * sinf(ms * 0.012f);
    p.bocaCurva = 1.f;
    p.bocaAncho = 40.f;
  } else if (preguntar.ficha == Preguntar::EDAD) {
    p.brazo = 0.7f * suave(ms / 400.f) * (1.f - suave((ms - 2200.f) / 500.f));
    p.bodyDY -= 4.f * p.brazo;
  }
}

void dibujarTecnica(Objetos::Tela &g) {
  const auto &d = Diario::libreta();
  const uint16_t claro = Objetos::color(0xFFFBE9), oro = Objetos::color(0xFFC84A);
  char t[48];
  Preguntar::renglon(g, 0, "BITO 1.11.0", oro);
  snprintf(t, sizeof(t), "Vida %08X", unsigned(Vida::estado().id));
  Preguntar::renglon(g, 1, t, claro);
  snprintf(t, sizeof(t), "Batería %u mV", unsigned(Bateria::milivoltios()));
  Preguntar::renglon(g, 2, t, claro);
  snprintf(t, sizeof(t), "Cuadros %u por s", unsigned(cuadrosPorSegundo));
  Preguntar::renglon(g, 3, t, claro);
  snprintf(t, sizeof(t), "Memoria %u KB", unsigned(ESP.getFreeHeap() / 1024));
  Preguntar::renglon(g, 4, t, claro);
  snprintf(t, sizeof(t), "Apagones %u", unsigned(d.apagones));
  Preguntar::renglon(g, 5, t, claro);
  snprintf(t, sizeof(t), "Encendido %u d %u h", unsigned(d.despiertoS / 86400), unsigned(d.despiertoS / 3600 % 24));
  Preguntar::renglon(g, 6, t, claro);
  snprintf(t, sizeof(t), "Récord %u d %u h", unsigned(d.recordS / 86400), unsigned(d.recordS / 3600 % 24));
  Preguntar::renglon(g, 7, t, claro);
}

// Deja a BITO libre para lo que se eligió. Lo que se puede cortar, se corta.
void atenderPedido(uint32_t ahora) {
  if (pedido == Menu::NADA) return;
  if (ahora - pedidoDesde > 12UL * 60000) {
    pedido = Menu::NADA;
    return;
  }
  // Esperar a que suelte el dedo con que eligió.
  if (toqueAbajoAntes) return;
  auto &planta = Merienda::mutableEscena();
  // Si ya está pasando justo eso, no hay nada que hacer.
  if ((pedido == Menu::TORMENTA && tormenta.activa() && !tormenta.cortada && tormenta.fase < Tormenta::SOL) ||
      (pedido == Menu::BANO && bano.activo()) ||
      (pedido == Menu::LIBRO && ocupacion.leyendo() && ocupacion.lectura != Ocupacion::CIERRA) ||
      (pedido == Menu::PLANTA && (planta.fase == Merienda::CRECE || planta.fase == Merienda::ESPERA))) {
    pedido = Menu::NADA;
    return;
  }
  if (ocupacion.leyendo()) return ocupacion.cerrarLibro(ahora);
  if (tormenta.activa()) return tormenta.disolver(ahora);
  if (juego.activo()) juego.cancelar(ahora, false);
  juegoPendienteToque = false;
  // Cantar puede cantar al lado de la planta.
  const bool canta = pedido == Menu::CANTAR, conPlanta = canta || pedido == Menu::PREGUNTAR;
  if (!conPlanta && planta.fase != Merienda::COMIDA && planta.fase != Merienda::CALMA) planta.ocultar(ahora);
  if (juego.activo() || regalo.activo() || regalo.pedidos || descanso.despertando || saludoPendiente ||
      mensajes.actual == &FRASE_VOLVISTE || bano.activo() || crecimiento.activo ||
      (conPlanta ? planta.fase == Merienda::COMIDA : planta.fase != Merienda::CALMA) || reaccion != REACCION_NADA || saltando || saltosRestantes || enTransicion)
    return;
  // Si suena algo o la melodía todavía no está lista, prueba en el próximo cuadro.
  if (canta) {
    if (!sonidoPermitido || !AudioBito::disponible()) {
      pedido = Menu::NADA;
      return;
    }
    if (digitalRead(BITO_PA_CTRL) || !cantarInventada(true)) return;
    pedido = Menu::NADA;
    cancionPendiente = false;
    Diario::cancion(), ++cantidadCanciones;
    mensajes.ocultar(ahora, azarEntre);
    ocupacion.frenar(ahora, azarEntre);
    programarCanto(ahora);
    programarJuego(ahora);
    return;
  }
  if ((pedido == Menu::JUGAR || pedido == Menu::BANO || pedido == Menu::NAVE || pedido == Menu::ESTRELLITA) && !ocupacion.centrado()) return ocupacion.irAlCentro();
  if (momento.activo()) momento.programar(ahora, azarEntre);
  if (animo.activo()) animo.programar(ahora, azarEntre);
  gesto = GESTO_NADA;
  curiosidad = CUR_NADA;
  miradaPedidoX = miradaPedidoY = tiltPedido = 0.f;
  mensajes.ocultar(ahora, azarEntre);
  const Menu::Evento e = pedido;
  pedido = Menu::NADA;
  if (e == Menu::TORMENTA) empezarTormenta(ahora);
  if (e == Menu::PREGUNTAR) {
    ocupacion.frenar(ahora, azarEntre);
    preguntar.empezar(ahora, elegirDespedida());
    preguntaVista = 0;
  }
  if (e == Menu::JUGAR && BITO_JUEGOS) {
    empezarJuego(ahora);
    juegoPedido = juego.activo();
  }
  if (e == Menu::SIESTA) {
    empezarSiesta(ahora);
    siestaPedida = descanso.pronto = true;
  }
  if (e == Menu::NAVE) {
    nave.empezar(ahora, esp_random());
    if (sonidoPermitido) AudioBito::cantar(CHIRP_CURIOUS, true);
  }
  if (e == Menu::ESTRELLITA) bengala.empezar(ahora, esp_random());
  if (e == Menu::CAMINAR) {
    ocupacion.caminar(ahora, topePaseo(), azarEntre);
    programarJuego(ahora);
  }
  if (e == Menu::BANO) {
    ocupacion.frenar(ahora, azarEntre);
    bano.empezar(ahora);
    atenderBano(ahora);
  }
  if (e == Menu::LIBRO) {
    abrirLibro(ahora);
    ocupacion.pedido = true;
  }
  if (e == Menu::PLANTA && planta.ofrecer(ahora)) {
    if (sonidoPermitido && !Bateria::baja()) AudioBito::cantar(AVISO_MACETA, true);
    ++cantidadMaceta;
  }
}

void pedirRegalo(uint32_t ahora) {
  regalo.pedir();
  registrarContacto(ahora);
  compania.contacto(Vida::estado().actividadMs);
  // Desde el baño avisa que ya viene. El regalo lo espera.
  if (bano.ausente()) golpearBano(ahora);
}

// ---- La nave y la estrellita: solo desde el menú ----

void tocarJuego(uint32_t ahora, int x, int y) {
  compania.contacto(Vida::estado().actividadMs);
  const bool suena = sonidoPermitido && !Bateria::baja();
  if (bengala.activa()) {
    if (bengala.tocar() && suena) AudioBito::cantar(CHIRP_MESSAGE, true);
    return;
  }
  const bool otra = nave.fase == Nave::ESTRELLAS;
  if (!nave.tocar(x, y, ahora)) return;
  if (otra) mensajes.ocultar(ahora, azarEntre);
  if (suena) AudioBito::cantar(otra ? CHIRP_CURIOUS : GOLPECITO, true);
}

void cerrarJuegos(uint32_t ahora) {
  nave.cerrar();
  bengala.cerrar();
  mensajes.ocultar(ahora, azarEntre);
  programarJuego(ahora);
  proximaCuriosidad = ahora + esperaCuriosidad();
  proximoGesto = ahora + esperaGesto();
}

void atenderJuegosMenu(uint32_t ahora) {
  const bool suena = sonidoPermitido && !Bateria::baja();
  if (nave.activa()) {
    const uint8_t s = nave.actualizar(ahora);
    if (suena) {
      if (s & Nave::PEGO) AudioBito::cantar(CHIRP_HAPPY, true);
      if (s & Nave::LUZ) AudioBito::cantar(CHIRP_CURIOUS, true);
      if (s & Nave::ENOJO) AudioBito::cantar(CHIRP_SAD, true);
      if (s & Nave::ESTRELLA) AudioBito::cantar(Canto(ESTRELLA_1 + nave.encendidas - 1), true);
    }
    if (s & Nave::PREMIO)
      mensajes.pedirExacta(nave.estrellas() == 3 ? FRASE_TRES : nave.estrellas() == 2 ? FRASE_DOS : FRASE_UNA,
                           ahora, Carga::visible(), 6000);
    if (s & Nave::FIN) cerrarJuegos(ahora);
  }
  if (bengala.activa()) {
    const uint8_t s = bengala.actualizar(ahora);
    if (suena && (s & Bengala::PRENDIO)) AudioBito::cantar(CHIRP_CURIOUS, true);
    if (s & Bengala::APAGO) {
      mensajes.pedirExacta(FRASE_LINDA, ahora, Carga::visible(), 3800);
      if (suena) AudioBito::cantar(CHIRP_HAPPY, true);
    }
    if (s & Bengala::FIN) cerrarJuegos(ahora);
  }
}

// La mano derecha de la pantalla, para lo que sostiene en alto.
void manoAlta(const Pose &p, float escala, float &x, float &y) {
  const float a = clampf(p.brazo + p.brazoDer, 0.f, 1.2f), e = escala / 100.f;
  x = float(BITO_CENTER_X + lienzo->correVisible) + (p.bodyDX + 72.f + 18.f * a) * e;
  y = float(BITO_SOMBRA_Y) + (bitoY(158.f, p.bodyDY) - 52.f * a - float(BITO_SOMBRA_Y)) * e;
}

void limpiarCara(Pose &p) {
  p.ojoFeliz = p.ojoLlanto = p.llanto = p.cejaTriste = p.cejaPlana = p.brilloHumedo = 0.f;
  p.enojo = p.pisoton = p.pisotonIzq = p.rubor = p.asombro = p.bocaAbierta = p.lengua = 0.f;
  p.brazo = p.brazoDer = p.hojaCaida = p.miradaX = p.miradaY = p.bodyDX = 0.f;
  p.bocaCurva = 0.72f;
  p.bocaAncho = 34.f;
}

void aplicarNave(Pose &p) {
  if (!nave.activa()) return;
  limpiarCara(p);
  const float t = nave.t;
  p.brazoDer = nave.brazo;
  p.miradaX = clampf((nave.x - 120.f) * 0.06f, -6.f, 6.f);
  p.miradaY = -4.f;
  if (nave.fase == Nave::PEGADA) {
    p.ojoFeliz = p.bocaCurva = p.ojoAbierto = 1.f;
    p.bocaAncho = 42.f;
    p.brazo = 0.8f * suave(t / 0.3f);
    p.brazoDer = 0.f;
    p.bodyDY -= 13.f * fabsf(sinf(t * 7.f));
  } else if (nave.fase == Nave::RAYO) {
    // Sube, se sacude y vuelve al piso con las hojas despeinadas.
    const float sube = nave.levanta() / 34.f, luz = nave.luz();
    p.bodyDX = 5.f * sinf(t * 26.f) * sube;
    p.sombra = 1.f - 0.45f * sube;
    p.hojaAgite = 9.f * sinf(t * 22.f) * luz;
    if (t < 3.45f) {
      p.asombro = clampf((t - 0.5f) * 3.f, 0.f, 1.f);
      p.brazo = (0.5f + 0.25f * sinf(t * 20.f)) * sube;
      p.miradaX = 0.f;
      if (t > 0.8f) {
        p.bocaAbierta = 0.5f;
        p.bocaAncho = 20.f;
      }
    }
  } else if (nave.fase == Nave::ESTRELLAS) {
    p.miradaX = 0.f;
    p.brazoDer = 0.f;
    const int n = nave.estrellas();
    if (!nave.listo) p.asombro = 0.3f;
    else if (n == 3) {
      p.ojoFeliz = p.bocaCurva = p.ojoAbierto = 1.f;
      p.bocaAncho = 42.f;
      p.brazo = 0.85f + 0.1f * sinf(t * 14.f);
      p.bodyDY -= 17.f * fabsf(sinf(t * 6.5f));
    } else if (n == 2) {
      p.ojoFeliz = p.bocaCurva = p.ojoAbierto = 1.f;
      p.bocaAncho = 42.f;
      p.brazo = 0.35f + 0.3f * fabsf(sinf(t * 9.f));
      p.bodyDY -= 4.f * fabsf(sinf(t * 9.f));
    } else {
      p.bocaCurva = 1.f;
      p.brazoDer = 0.75f + 0.18f * sinf(t * 9.f);
    }
  }
  if (nave.enojo > 0.f) {
    const float k = clampf(nave.enojo * 3.f, 0.f, 1.f);
    p.enojo = 0.95f * k;
    p.rubor = 0.7f * k;
    p.pisoton = k * fabsf(sinf(nave.total * 9.f));
    p.brazo = -0.35f * k;
    p.brazoDer *= 1.f - k;
    p.bocaCurva = lerpf(p.bocaCurva, -0.9f, k);
    p.bocaAncho = lerpf(p.bocaAncho, 21.f, k);
  }
}

void aplicarBengala(Pose &p) {
  if (!bengala.activa()) return;
  limpiarCara(p);
  const float t = bengala.t;
  const bool arde = bengala.arde();
  p.brazo = -0.1f;
  p.brazoDer = 0.72f + 0.03f * sinf(t * 2.5f);
  p.hojaVaiven = 1.5f * sinf(t * 1.8f);
  if (arde) {
    p.miradaX = 5.f;
    p.miradaY = -2.5f + 3.f * bengala.consumida();
    p.asombro = 0.5f;
    p.bocaCurva = 1.f;
    p.bocaAncho = 38.f;
    if (t < Bengala::PRENDE_S + 1.8f) {
      p.bocaAbierta = 0.38f;
      p.bocaAncho = 18.f;
    }
  }
  if (bengala.mas > 0.f || t > Bengala::APAGA_S + 1.2f) {
    p.ojoFeliz = p.bocaCurva = p.ojoAbierto = 1.f;
    p.bocaAbierta = 0.f;
    p.bocaAncho = 42.f;
  }
  if (bengala.mas > 0.f) p.bodyDY -= 6.f * fabsf(sinf(t * 8.f));
  float mx, my;
  manoAlta(p, float(crecimiento.escala), mx, my);
  bengala.sostener(mx, my);
}

// Van sobre BITO ya dibujado: el cielo solo pinta donde quedó el fondo.
void dibujarJuegosMenu(Objetos::Tela &g) {
  if (nave.activa()) {
    float mx, my;
    manoAlta(poseVisible, float(Nave::ESCALA), mx, my);
    Nave::cielo(g, C_FONDO, nave.total * 2.5f, nave.total);
    Nave::dibujar(g, nave, mx, my);
    return;
  }
  Nave::cielo(g, C_FONDO, bengala.t * 2.5f, bengala.t);
  Bengala::varilla(g, bengala);
  Bengala::iluminar(g, bengala);
  Bengala::chispas(g, bengala);
}

// Curioso con las nubes, asustado con lo gris, enojado con la lluvia.
void aplicarTormenta(uint32_t ahora, Pose &p) {
  if (!tormenta.activa() || reaccion != REACCION_NADA) return;
  const float ms = float(ahora - tormenta.desde);
  const float entra = suave(ms / 500.f);
  // La escena manda sobre el ánimo de base.
  p.ojoFeliz = p.ojoLlanto = p.llanto = p.cejaTriste = p.cejaPlana = p.brilloHumedo = 0.f;
  p.bocaAbierta = p.lengua = 0.f;
  p.bocaCurva = 0.6f;
  p.bocaAncho = 26.f;
  if (tormenta.fase == Tormenta::LLEGAN || tormenta.fase == Tormenta::ALIVIO) {
    // Sigue a la última que llegó.
    int k = 0;
    for (int i = 0; i < Tormenta::NUBES; ++i) if (tormenta.vino[i]) k = i;
    const float x = Tormenta::lugarNube(tormenta, k, ahora);
    p.miradaX = lerpf(p.miradaX, clampf((x - 120.f) / 15.f, -7.f, 7.f), entra);
    p.miradaY = lerpf(p.miradaY, -5.f, entra);
    p.asombro = 0.25f * entra;
  } else if (tormenta.fase == Tormenta::GRIS) {
    const float u = suave(ms / 4000.f);
    p.miradaY = -5.f;
    p.miradaX = 5.f * sinf(ms * 0.0011f);
    p.asombro = 0.25f + 0.35f * u;
    p.bocaCurva = lerpf(0.6f, -0.35f, u);
    p.bocaAncho = lerpf(26.f, 18.f, u);
    p.hojaCaida = lerpf(p.hojaCaida, 0.6f, u);
  } else if (tormenta.fase == Tormenta::SUSTO) {
    // Va y viene a los saltitos, con los brazos arriba.
    const float salto = fabsf(sinf(ms * 0.0088f)) * suave((float(Tormenta::SUSTO_MS) - ms) / 500.f);
    p.bodyDY -= 15.f * salto;
    p.sombra *= 1.f - 0.25f * salto;
    p.squashY *= 1.f - 0.06f * (1.f - salto);
    p.asombro = 1.f;
    p.brazo = 0.85f + 0.15f * sinf(ms * 0.025f);
    p.miradaX = 5.f * cosf(ms * 2.f * float(M_PI) / 2500.f);
    p.miradaY = -2.f;
    p.hojaAgite += 4.f * sinf(ms * 0.02f);
    p.bocaAbierta = 0.45f;
    p.bocaAncho = 19.f;
  } else if (tormenta.fase == Tormenta::RAYOS) {
    // Tiembla y pega un salto con cada rayo.
    const float r = tormenta.rayo ? float(ahora - tormenta.rayo) : 9999.f;
    if (r < 420.f) p.bodyDY -= 14.f * sinf(r / 420.f * float(M_PI));
    p.bodyDX += 1.3f * sinf(ms * 0.06f);
    p.asombro = 0.8f;
    p.miradaY = -4.f;
    p.brazo = r < 700.f ? 0.9f : 0.35f;
    p.hojaCaida = 0.55f;
    p.bocaCurva = -0.5f;
    p.bocaAncho = 20.f;
    if (r < 500.f) {
      p.bocaAbierta = 0.45f;
      p.bocaAncho = 17.f;
    }
  } else if (tormenta.enojado()) {
    // Con cada ayuda afloja la bronca. Si se fue sola, le dura un rato.
    float u = tormenta.fase == Tormenta::LLUVIA ? entra : suave((float(Tormenta::ENOJO_MS) - ms) / 2500.f);
    if (tormenta.golpes && tormenta.ayudado) u *= 1.f - float(tormenta.golpes) / float(tormenta.necesarios);
    const float mojado = tormenta.lluvia;
    // Tres pisotones, una pausa mirando al costado y vuelta a empezar.
    const float ciclo = float(uint32_t(ahora - tormenta.desde) % 6400);
    const float pisa = ciclo < 2100.f ? fabsf(sinf(ciclo * float(M_PI) / 700.f)) : 0.f;
    const float mira = suave((ciclo - 2600.f) / 400.f) * (1.f - suave((ciclo - 5200.f) / 500.f));
    const float niega = tramoNo(ciclo);
    p.enojo = u;
    p.pisoton = pisa * u;
    p.squashY *= 1.f - 0.03f * pisa * u;
    p.squashX *= 1.f + 0.035f * u;
    p.rubor = 0.75f * u;
    p.ojoAbierto *= 1.f - 0.2f * u;
    p.miradaX = lerpf(p.miradaX, -6.f * mira + 5.f * niega, u);
    p.miradaY = lerpf(p.miradaY, mojado > 0.3f ? -2.5f * mira : 0.f, u);
    p.brazo = lerpf(p.brazo, -0.35f + 0.3f * pisa, u);
    p.hojaCaida = lerpf(p.hojaCaida, 0.85f, mojado);
    p.bocaCurva = lerpf(0.3f, -0.95f, u);
    p.bocaAncho = lerpf(24.f, 21.f, u);
  } else if (tormenta.fase == Tormenta::SOL) {
    // Se sacude el agua, salta tres veces y festeja.
    const float sacude = 1.f - suave((ms - 700.f) / 300.f);
    p.bodyDX += 5.f * sinf(ms * 0.045f) * sacude;
    p.hojaAgite += 6.f * sinf(ms * 0.05f) * sacude;
    const float s = ms - 1000.f;
    if (s > 0.f && s < 1800.f) {
      const float salto = fabsf(sinf(s * float(M_PI) / 600.f));
      p.bodyDY -= 17.f * salto;
      p.sombra *= 1.f - 0.25f * salto;
    }
    const float alegre = suave(s / 300.f);
    p.brazo = lerpf(p.brazo, 0.85f + 0.15f * sinf(ms * 0.012f), alegre * (1.f - suave((ms - 8000.f) / 800.f)));
    p.ojoFeliz = alegre > 0.5f ? 1.f : 0.f;
    p.ojoAbierto = 1.f;
    p.bocaCurva = 1.f;
    p.bocaAncho = 40.f;
  }
}

// Un «no» con la cabeza al final de cada ciclo.
float tramoNo(float ciclo) {
  return ciclo > 5500.f ? sinf((ciclo - 5500.f) * 2.f * float(M_PI) / 450.f) : 0.f;
}

void quejarse(uint32_t ahora) {
  if (mensajes.actual || regalo.activo() || !plazoCumplido(ahora, proximaQueja)) return;
  mensajes.pedirExacta(FRASES_TORMENTA[queja++ % TORMENTAS], ahora, Carga::visible(), BITO_TORMENTA_CARTEL_MS);
  ++cantidadCarteles;
  proximaQueja = ahora + BITO_TORMENTA_CARTEL_MS + azarEntre(BITO_TORMENTA_CARTEL_MS * 2, BITO_TORMENTA_CARTEL_MS * 4);
}

void empezarTormenta(uint32_t ahora) {
  tormenta.empezar(ahora);
  curiosidad = CUR_NADA;
  miradaPedidoX = miradaPedidoY = tiltPedido = 0.f;
  ++cantidadTormentas;
  Diario::tormenta();
  if (sonidoPermitido) AudioBito::cantar(CHIRP_CURIOUS, true);
}

// Viene de día, sin cortar nada y si hubo alguien cerca en las últimas dos horas.
void atenderTormenta(uint32_t ahora) {
  if (!tormenta.programada) tormenta.programar(ahora, BITO_TORMENTA_PRIMERA_MIN_MS, BITO_TORMENTA_PRIMERA_MAX_MS);
  if (!tormenta.activa()) {
    const bool esperaBano = !bano.hecho && segundosLocales >= Bano::DESDE_S - 900 && segundosLocales <= Bano::HASTA_S;
    if (BITO_JUEGOS && BITO_JUEGO_TORMENTA && tormenta.vence(ahora) && banoLibre(ahora) && !esperaBano &&
        !descanso.despertando && ahora - descanso.ultimoContacto < BITO_PRESENCIA_MS)
      empezarTormenta(ahora);
    return;
  }
  // Un mimo mientras rezonga le saca la bronca.
  if (tormenta.fase == Tormenta::ENOJO && reaccion != REACCION_NADA) return finTormenta(ahora);
  if (Bateria::baja()) tormenta.despejar();
  const bool suena = sonidoPermitido && !Bateria::baja();
  const Tormenta::Fase previa = tormenta.fase;
  const Tormenta::Suceso s = tormenta.actualizar(ahora);
  if (previa != Tormenta::LLUVIA && tormenta.fase == Tormenta::LLUVIA) proximaQueja = ahora + 2500;
  if (tormenta.fase == Tormenta::LLUVIA && !tormenta.golpes) quejarse(ahora);
  if (s == Tormenta::TRUENO && suena) AudioBito::cantar(TRUENO);
  if (s == Tormenta::SALE_SOL) {
    ajustarFelicidad(6);
    Vida::cuidado();
    mensajes.ocultar(ahora, azarEntre);
    if (suena) AudioBito::cantar(CHIRP_HAPPY, true);
  }
  if (tormenta.fase == Tormenta::SOL && !tormenta.agradecio && ahora - tormenta.desde > 6500) {
    tormenta.agradecio = true;
    mensajes.pedirExacta(FRASE_GRACIAS, ahora, Carga::visible(), 6000);
  }
  if (s == Tormenta::SE_FUE)
    mensajes.pedirExacta(FRASE_FEA, ahora, Carga::visible(), BITO_TORMENTA_CARTEL_MS);
  if (s == Tormenta::TERMINA) finTormenta(ahora);
}

void finTormenta(uint32_t ahora) {
  tormenta.programar(ahora, BITO_TORMENTA_MIN_MS, BITO_TORMENTA_MAX_MS);
  programarJuego(ahora);
  momento.programar(ahora, azarEntre);
  proximaCuriosidad = ahora + esperaCuriosidad();
  proximoGesto = ahora + esperaGesto();
}

void aplicarMomento(uint32_t ahora, Pose &p) {
  if (!momento.activo() || reaccion != REACCION_NADA) return;
  const float ms = float(ahora - momento.desde), total = float(Momentos::duracion(momento.tipo));
  const float u = suave(ms / 450.f) * suave((total - ms) / 600.f);
  if (momento.tipo == Momentos::CURIOSO) {
    // Se asoma hacia un lado, después hacia el otro, con una hojita parada.
    const float lado = 1.f - 2.f * suave((ms - total * 0.45f) / 700.f);
    p.miradaX = lerpf(p.miradaX, 6.f * lado, u);
    p.miradaY = lerpf(p.miradaY, -1.5f, u);
    p.bodyDX += 7.f * lado * u;
    p.asombro = 0.35f * u;
    p.hojaVaiven += 5.f * lado * u;
    p.bocaCurva = lerpf(p.bocaCurva, 0.35f, u);
    p.bocaAncho = lerpf(p.bocaAncho, 18.f, u);
  } else if (momento.tipo == Momentos::SORPRESA) {
    // Un salto chiquito, ojos y boca redondos, y al final se ríe.
    const float susto = u * (1.f - suave((ms - 2600.f) / 500.f));
    if (ms < 420.f) p.bodyDY -= 16.f * sinf(ms / 420.f * float(M_PI));
    p.asombro = susto;
    p.brazo = lerpf(p.brazo, 0.55f, susto);
    p.hojaCaida *= 1.f - susto;
    p.hojaAgite += 3.f * susto * suave((900.f - ms) / 500.f);
    if (susto > 0.4f && p.canto < 0.08f) {
      p.bocaAbierta = 0.4f;
      p.bocaAncho = 17.f;
    }
    const float risa = u - susto;
    p.bocaCurva = lerpf(p.bocaCurva, 1.f, risa);
    if (risa > 0.5f) p.ojoFeliz = 1.f;
  } else if (momento.tipo == Momentos::VERGUENZA) {
    // Se sonroja, baja la mirada, espía de reojo y se balancea.
    const float espia = suave((ms - 3200.f) / 300.f) * (1.f - suave((ms - 4300.f) / 300.f));
    p.rubor = u;
    p.miradaX = lerpf(p.miradaX, -5.f + 7.f * espia, u);
    p.miradaY = lerpf(p.miradaY, 5.f - 5.f * espia, u);
    p.bodyDX += 4.f * sinf(ms * 0.0032f) * u;
    p.brazo = lerpf(p.brazo, 0.18f, u);
    p.hojaCaida += 0.22f * u;
    p.ojoAbierto *= 1.f - 0.22f * u;
    p.bocaCurva = lerpf(p.bocaCurva, 0.75f, u);
    p.bocaAncho = lerpf(p.bocaAncho, 17.f, u);
  } else {
    // Rebota con los brazos arriba.
    const float salto = fabsf(sinf(ms * 0.0085f));
    p.bodyDY -= 13.f * salto * u;
    p.squashY *= 1.f - 0.05f * (1.f - salto) * u;
    p.brazo = lerpf(p.brazo, 0.8f + 0.2f * sinf(ms * 0.017f), u);
    p.hojaAgite += 3.5f * sinf(ms * 0.02f) * u;
    p.bocaCurva = lerpf(p.bocaCurva, 1.f, u);
    p.bocaAncho = lerpf(p.bocaAncho, 40.f, u);
    if (u > 0.5f) {
      p.ojoFeliz = 1.f;
      p.ojoAbierto = 1.f;
    }
  }
}

void aplicarBano(uint32_t ahora, Pose &p) {
  if (!bano.activo()) return;
  const float ms = float(ahora - bano.desde);
  if (bano.fase == Bano::APURO) {
    // Se retuerce cada vez más rápido y mira hacia la salida.
    const float u = suave(ms / 700.f);
    const float ritmo = sinf(ms * 0.012f + ms * ms * 0.0000008f);
    p.bodyDX += 5.f * ritmo * u;
    p.bodyDY += 2.5f * fabsf(ritmo) * u;
    p.squashX *= 1.f - 0.04f * u;
    p.brazo = lerpf(p.brazo, -0.8f, u);
    p.hojaAgite += 3.f * ritmo * u;
    p.miradaX = lerpf(p.miradaX, -6.f, suave((ms - 1800.f) / 500.f));
    p.bocaCurva = lerpf(p.bocaCurva, 0.05f, u);
    p.bocaAncho = lerpf(p.bocaAncho, 20.f, u);
  } else if (bano.fase == Bano::SALE || bano.fase == Bano::VUELVE) {
    const bool vuelve = bano.fase == Bano::VUELVE;
    const float paso = sinf(ms * (vuelve ? 0.010f : 0.014f));
    const float u = suave((float(Bano::CAMINA_MS) - ms) / 500.f);
    p.bodyDY -= 6.f * fabsf(paso) * u;
    p.bodyDX += 3.f * paso * u;
    p.hojaVaiven += (vuelve ? -4.f : 4.f) * u;
    p.miradaX = (vuelve ? 6.f : -6.f) * u;
    p.brazo = 0.25f * paso * u;
    if (vuelve) p.bocaCurva = 1.f;
  } else if (bano.fase == Bano::LAVADO && reaccion == REACCION_NADA) {
    const float u = suave(ms / 400.f) * suave((float(Bano::LAVADO_MS) - ms) / 600.f);
    p.brazo = lerpf(p.brazo, 0.35f + 0.12f * sinf(ms * 0.011f), u);
    p.ojoFeliz = fmaxf(p.ojoFeliz, u);
    if (u > 0.5f) p.ojoAbierto = 1.f;
    p.bocaCurva = lerpf(p.bocaCurva, 1.f, u);
  }
}

void actualizarAnimacion(uint32_t ahora) {
  Pose destino = poseAnimo();
  float t = 1.f;
  if (enTransicion) {
    t = suave(float(ahora - transicionDesde) / float(TRANSICION_MS));
    if (ahora - transicionDesde >= TRANSICION_MS) {
      enTransicion = false;
      t = 1.f;
    }
  }

  Pose p = enTransicion ? mezclar(poseDesde, destino, t) : destino;

  if (enTransicion && estiloDesde != estiloHacia) {
    if (t < 0.5f) {
      p.ojoAbierto = lerpf(poseDesde.ojoAbierto, 0.f, t * 2.f);
      p.ojoFeliz = poseDesde.ojoFeliz;
      p.ojoLlanto = poseDesde.ojoLlanto;
    } else {
      p.ojoAbierto = lerpf(0.f, destino.ojoAbierto, (t - 0.5f) * 2.f);
      p.ojoFeliz = destino.ojoFeliz;
      p.ojoLlanto = destino.ojoLlanto;
    }
  }

  aplicarVida(ahora, p);
  if (reaccion != REACCION_NADA) {
    if (ahora - reaccionDesde >= reaccionDuracion) {
      terminarReaccion(ahora);
    } else {
      const float u = float(ahora - reaccionDesde) / float(reaccionDuracion);
      const float onda = sinf(clampf(u, 0.f, 1.f) * float(M_PI));
      if (reaccion == REACCION_ATENCION) {
        p.miradaX += clampf(float(atencionX - BITO_CENTER_X) / 18.f, -6.f, 6.f);
        p.miradaY += clampf(float(atencionY - bitoY(119.f, 0.f)) / 22.f, -4.f, 4.f);
        p.hojaAgite += 3.5f * onda;
        p.ojoAbierto = clampf(p.ojoAbierto + 0.08f * onda, 0.f, 1.f);
      } else if (reaccion == REACCION_CARICIA) {
        p.ojoAbierto = 0.f;
        p.ojoFeliz = 0.f;
        p.ojoLlanto = 0.f;
        p.cejaPlana = 0.f;
        p.cejaTriste = 0.f;
        p.bocaCurva = 0.95f;
        p.bocaAbierta = 0.f;
        p.bocaAncho = 36.f;
        p.lengua = 0.f;
        p.llanto = 0.f;
        p.bodyDX += 3.2f * sinf(u * 4.f * float(M_PI));
        p.hojaVaiven += 2.8f * sinf(u * 4.f * float(M_PI) - 0.5f);
      } else if (reaccion == REACCION_COSQUILLAS) {
        p.ojoFeliz = 1.f;
        p.ojoLlanto = 0.f;
        p.ojoAbierto = 1.f;
        p.cejaPlana = 0.f;
        p.cejaTriste = 0.f;
        p.bocaCurva = 1.f;
        p.bocaAbierta = 1.f;
        p.bocaAncho = 43.f;
        p.lengua = 1.f;
        p.brazo = 1.f;
        p.llanto = 0.f;
        p.hojaCaida *= 0.2f;
      }
    }
  }

  if (saltosRestantes > 0 || saltando) {
    if (!saltando) {
      saltando = true;
      saltoDesde = ahora;
    }
    const uint32_t dt = ahora - saltoDesde;
    if (dt < 90) {
      const float u = float(dt) / 90.f;
      p.squashY *= lerpf(1.f, 0.90f, u);
      p.squashX *= lerpf(1.f, 1.06f, u);
      p.bodyDY += 2.f * u;
    } else if (dt < 250) {
      const float u = float(dt - 90) / 160.f;
      const float arco = sinf(u * float(M_PI));
      p.bodyDY -= 9.f * arco;
      p.sombra *= lerpf(1.f, 0.72f, arco);
      p.squashY *= lerpf(0.94f, 1.04f, u);
    } else if (dt < 360) {
      const float u = float(dt - 250) / 110.f;
      p.squashY *= lerpf(1.f, 0.92f, 1.f - fabsf(u - 0.35f));
      p.bodyDY += 1.5f * (1.f - u);
      p.hojaCaida += 0.18f * sinf(u * float(M_PI));
    } else {
      saltando = false;
      if (saltosRestantes > 0) --saltosRestantes;
    }
  }

  if (p.llanto > 0.4f) {
    const float sollozo = sinf(float(ahora) * 0.018f);
    p.bodyDY += sollozo * 1.4f;
    p.bocaAbierta = clampf(p.bocaAbierta + 0.08f * sinf(float(ahora) * 0.03f), 0.4f, 1.f);
  }

  aplicarRutina(ahora, p);
  aplicarOcupacion(ahora, p);
  aplicarHumor(ahora, p);
  aplicarMerienda(ahora, p);
  aplicarBano(ahora, p);
  aplicarMomento(ahora, p);
  aplicarTormenta(ahora, p);
  aplicarRegalo(ahora, p);
  aplicarPreguntar(ahora, p);
  aplicarNave(p);
  aplicarBengala(p);
  if (poseJuego.activo && reaccion == REACCION_NADA && !saltando) {
    const float peso = poseJuego.peso;
    p.miradaX = lerpf(p.miradaX, poseJuego.miradaX, peso);
    p.miradaY = lerpf(p.miradaY, poseJuego.miradaY, peso);
    p.brazo = lerpf(p.brazo, poseJuego.brazo, peso);
    p.brazoDer = poseJuego.brazoDer * peso;
    p.hojaCaida += poseJuego.hojaCaida * peso;
    p.ojoFeliz = fmaxf(p.ojoFeliz, poseJuego.feliz * peso);
    if (poseJuego.feliz > 0.5f) p.ojoAbierto = 1.f;
    p.bocaCurva = lerpf(p.bocaCurva, 1.f, poseJuego.feliz * peso);
    p.bocaAncho = lerpf(p.bocaAncho, 40.f, poseJuego.feliz * peso);
    if (poseJuego.bocaRedonda && p.canto < 0.08f) {
      p.bocaAbierta = 0.4f;
      p.bocaAncho = 17.f;
    }
  }
  anotarHojaJuego(p);
  // El sensor no distingue un paseo de una mano: festejar solo si no hay nada en curso.
  if (paseo.enRegreso(ahora) && reaccion == REACCION_NADA && !juego.activo() &&
      !enEscena() && !bano.activo() && Merienda::escena().fase != Merienda::COMIDA) {
    const float u = suave(float(ahora - paseo.regresoDesde) / 700.f) *
                    (1.f - suave((float(ahora - paseo.regresoDesde) - 2800.f) / 1400.f));
    p.ojoFeliz = u;
    p.ojoAbierto = 1.f;
    p.bocaCurva = lerpf(p.bocaCurva, 1.f, u);
    p.brazo = lerpf(p.brazo, 0.85f, u);
    p.hojaAgite += 3.f * u;
  }
  if (Bateria::baja() && !descanso.despertando && reaccion == REACCION_NADA && !saltando)
    p.brazo = -0.7f;
  p.canto = AudioBito::apertura();
  p.bodyDY -= 2.f * p.canto;
  p.hojaAgite += 2.f * p.canto;
  poseVisible = p;
  if (descanso.regresoMs(ahora)) gotas[0] = gotas[1] = {};
  else actualizarGotas(ahora, p);
}

void capsula(Adafruit_GFX &g, float x0, float y0, float x1, float y1, float r,
             uint16_t color) {
  const int pasos = 8;
  for (int i = 0; i <= pasos; ++i) {
    const float t = float(i) / float(pasos);
    g.fillCircle(iround(lerpf(x0, x1, t)), iround(lerpf(y0, y1, t)), iround(r), color);
  }
}

void trazoCurva(Adafruit_GFX &g, float x0, float y0, float cx, float cy, float x1,
                float y1, float r, uint16_t color) {
  float px = x0, py = y0;
  const int pasos = 14;
  for (int i = 1; i <= pasos; ++i) {
    const float t = float(i) / float(pasos);
    const float u = 1.f - t;
    const float x = u * u * x0 + 2.f * u * t * cx + t * t * x1;
    const float y = u * u * y0 + 2.f * u * t * cy + t * t * y1;
    capsula(g, px, py, x, y, r, color);
    px = x;
    py = y;
  }
}

void hoja(Adafruit_GFX &g, float bx, float by, float tx, float ty, float ancho,
          uint16_t relleno, uint16_t nervio) {
  const float dx = tx - bx, dy = ty - by;
  const float len = sqrtf(dx * dx + dy * dy) + 0.001f;
  const float nx = -dy / len, ny = dx / len;
  const float mx = (bx + tx) * 0.5f, my = (by + ty) * 0.5f;
  g.fillTriangle(iround(tx), iround(ty), iround(mx + nx * ancho),
                 iround(my + ny * ancho), iround(bx), iround(by), relleno);
  g.fillTriangle(iround(tx), iround(ty), iround(mx - nx * ancho),
                 iround(my - ny * ancho), iround(bx), iround(by), relleno);
  g.fillCircle(iround(mx), iround(my), iround(ancho * 0.72f), relleno);
  g.fillCircle(iround(tx), iround(ty), 2, relleno);
  g.fillCircle(iround(bx), iround(by), 3, relleno);
  capsula(g, bx, by, tx, ty, 1.1f, nervio);
}

void dibujarBrazo(Adafruit_GFX &g, float lado, const Pose &p, float cx) {
  const float dy = p.bodyDY;
  const float alza = p.brazo + (lado > 0.f ? p.brazoDer : 0.f);
  const float x0 = cx + lado * 60.f;
  const float y0 = bitoY(158.f, dy) + (alza < 0.f ? 8.f : 0.f);
  const float x1 = cx + lado * (72.f + 18.f * (alza > 0.f ? alza : 0.f) + 4.f * (alza < 0.f ? -alza : 0.f));
  const float y1 = bitoY(158.f, dy) - 52.f * (alza > 0.f ? alza : 0.f) + (alza < 0.f ? 18.f : 0.f);
  capsula(g, x0, y0, x1, y1, 8.6f, C_CONTORNO);
  capsula(g, x0, y0, x1, y1, 6.5f, C_CUERPO);
}

void dibujarLagrima(Adafruit_GFX &g, float x, float y, float escala) {
  const float rw = 0.5f * float(BITO_LAGRIMA_ANCHO) * escala;
  const float rh = 0.5f * float(BITO_LAGRIMA_ALTO) * escala;
  if (rw < 1.2f || rh < 1.6f) return;
  const int ix = iround(x);
  const int iy = iround(y);
  g.fillEllipse(ix, iy, iround(rw + 1.4f), iround(rh + 1.4f), C_LAGRIMA_BORDE);
  g.fillTriangle(ix, iround(y - rh - 3.2f * escala), iround(x - rw - 1.2f), iy,
                 iround(x + rw + 1.2f), iy, C_LAGRIMA_BORDE);
  g.fillEllipse(ix, iy, iround(rw), iround(rh), C_LAGRIMA);
  g.fillTriangle(ix, iround(y - rh - 1.6f * escala), iround(x - rw), iy, iround(x + rw), iy,
                 C_LAGRIMA);
  g.fillCircle(iround(x - rw * 0.28f), iround(y - rh * 0.22f), iround(1.6f + escala), C_BLANCO);
}

void dibujarPie(Adafruit_GFX &g, int x, int y) {
  g.fillEllipse(x, y, 20, 11, C_CONTORNO);
  g.fillEllipse(x, y, 18, 9, C_CUERPO);
}

void dibujarOjoOval(Adafruit_GFX &g, float x, float y, float abierto, float mx,
                    float my, bool humedo, float asombro) {
  const float alto = (16.f + 3.5f * asombro) * clampf(abierto, 0.08f, 1.f);
  const float ancho = 11.5f + .1f * (100 - crecimiento.escala) + Vida::rasgos().ojo + 2.f * asombro;
  if (abierto < 0.28f) {
    capsula(g, x - 10.f, y + 1.f, x + 10.f, y + 1.f, 2.2f, C_CARA);
    return;
  }
  g.fillEllipse(iround(x), iround(y), iround(ancho + 1.2f), iround(alto + 1.2f),
                C_CONTORNO);
  g.fillEllipse(iround(x), iround(y), iround(ancho), iround(alto), C_CARA);
  const float hx = x - 3.4f + mx * 0.25f;
  const float hy = y - alto * 0.38f + my * 0.2f;
  g.fillCircle(iround(hx), iround(hy), 3, C_BLANCO);
  g.fillCircle(iround(hx + 3.2f), iround(hy + 4.4f), 1, C_BLANCO);
  if (humedo) {
    g.fillCircle(iround(x + 4.f), iround(y + alto * 0.45f), 2, C_LAGRIMA);
  }
}

void dibujarOjoFeliz(Adafruit_GFX &g, float x, float y) {
  trazoCurva(g, x - 12.f, y + 4.f, x, y - 10.f, x + 12.f, y + 4.f, 2.3f, C_CARA);
}

void dibujarOjoLlanto(Adafruit_GFX &g, float x, float y, float lado) {
  if (lado < 0.f) {
    capsula(g, x - 8.f, y - 8.f, x + 7.f, y, 2.1f, C_CARA);
    capsula(g, x + 7.f, y, x - 8.f, y + 8.f, 2.1f, C_CARA);
  } else {
    capsula(g, x + 8.f, y - 8.f, x - 7.f, y, 2.1f, C_CARA);
    capsula(g, x - 7.f, y, x + 8.f, y + 8.f, 2.1f, C_CARA);
  }
}

void dibujarCejas(Adafruit_GFX &g, float x, float y, float lado, const Pose &p) {
  const float triste = p.cejaTriste;
  const float plana = p.cejaPlana;
  float y0 = y - 20.f;
  float y1 = y - 20.f;
  if (plana > 0.4f) {
    y0 = y - 18.f;
    y1 = y - 18.f;
  }
  if (triste > 0.2f) {
    y0 = y - 18.f - 5.f * triste;
    y1 = y - 20.f + 3.f * triste;
    // De pena, el lado de la nariz va más alto. Al revés parece enojo.
    if (lado < 0.f) {
      const float tmp = y0;
      y0 = y1;
      y1 = tmp;
    }
  }
  if (p.enojo > 0.05f) {
    // Hacia la nariz bajan, y casi tocan el ojo.
    const float baja = 8.f * p.enojo;
    y0 = y - 21.f + (lado < 0.f ? -3.f * p.enojo : baja);
    y1 = y - 21.f + (lado < 0.f ? baja : -3.f * p.enojo);
  }
  capsula(g, x - 13.f, y0, x + 13.f, y1, 2.0f + 0.8f * p.enojo, C_CARA);
}

void dibujarBoca(Adafruit_GFX &g, float x, float y, const Pose &p) {
  const float w = p.bocaAncho * 0.5f;
  if (p.bocaAbierta > 0.35f) {
    const float alto = 7.f + 8.f * p.bocaAbierta - 3.f * p.canto;
    g.fillEllipse(iround(x), iround(y + 3.f), iround(w), iround(alto), C_CARA);
    g.fillEllipse(iround(x), iround(y + 4.f), iround(w - 2.4f), iround(alto - 2.2f),
                  C_BOCA);
    if (p.lengua > 0.3f) {
      g.fillEllipse(iround(x), iround(y + 6.f + alto * 0.15f), iround(w * 0.48f),
                    iround(4.5f + 2.f * p.lengua), C_LENGUA);
    }
    return;
  }

  const float curva = p.bocaCurva * 9.f;
  trazoCurva(g, x - w, y, x, y + curva, x + w, y, 2.1f, C_CARA);
  if (p.canto > 0.05f) {
    const int centroY = iround(y + curva * 0.5f);
    const int alto = iround(2.f + 6.f * p.canto);
    g.fillEllipse(iround(x), centroY, 9, alto, C_CARA);
    g.fillEllipse(iround(x), centroY, 7, alto - 2, C_BOCA);
  }
}

void programarCanto(uint32_t ahora) { compania.anotarCanto(ahora, azarEntre); }

// La pausa del cartel vive en Mensajes. El cambio de modo la acorta o la alarga.
void atenderCambioModo(uint32_t ahora) {
  if (compania.modo == modoAnterior) return;
  const Compania::Plazos p = Compania::plazosDe(compania.modo);
  if (!mensajes.actual)
    mensajes.espera = Compania::ajustarPlazo(ahora, mensajes.desde, mensajes.espera, p.cartelMin,
                                             p.cartelMax, compania.modo < modoAnterior, azarEntre);
  modoAnterior = compania.modo;
}

int juegoX(float x) { return BITO_CENTER_X + iround((x - BITO_CENTER_X) * crecimiento.escala / 100.f); }
int juegoY(float y) { return BITO_SOMBRA_Y + iround((y - BITO_SOMBRA_Y) * crecimiento.escala / 100.f); }

// Puntas de las hojas en pantalla, donde se posa la mariposa.
void anotarHojaJuego(const Pose &p) {
  const float dy = p.bodyDY;
  const float caida = p.hojaCaida;
  const float vaiven = p.hojaVaiven;
  juego.escala = crecimiento.escala / 100.f;
  juego.hojaIzqX = juegoX(bitoX(lerpf(93.f + Vida::rasgos().hoja, 78.f, caida), p.bodyDX) + vaiven + p.hojaAgite);
  juego.hojaIzqY = juegoY(bitoY(lerpf(25.f, 56.f, caida), dy) + caida * 2.f);
  juego.hojaDerX = juegoX(bitoX(lerpf(155.f, 174.f, caida), p.bodyDX) + vaiven - p.hojaAgite * 0.75f);
  juego.hojaDerY = juegoY(bitoY(lerpf(40.f - Vida::rasgos().hoja, 66.f, caida), dy) + caida * 2.f);
}

void actualizarMensajesYCanto(uint32_t ahora) {
  const bool ocupado = reaccion != REACCION_NADA || toqueAbajoAntes || enTransicion ||
                       saltando || saltosRestantes > 0 || gesto != GESTO_NADA ||
                       juego.activo() || bano.activo() || momento.activo() || enEscena() ||
                       !AudioBito::permiteAutomatico(ahora);
  const Frase *anterior = mensajes.actual;
  const Emocion visible = animo.visible(emocion);
  const bool triste = visible == TRISTE || visible == MUY_TRISTE;
  const Compania::Plazos plazos = Compania::plazosDe(compania.modo);
  mensajes.fijarPausa(plazos.cartelMin, plazos.cartelMax);
  const bool pideHambre = Merienda::escena().pideFrase(Vida::estado().actividadMs, Vida::estado().etapa);
  // Con cara de enojado o triste no dice que está feliz.
  mensajes.actualizar(ahora, humorEnojo + humorTriste + humorLlanto > 0.5f ? SERIO : visible, ocupado || hambriento() || ocupacion.leyendo() || descanso.velada, azarEntre,
                      descanso.etapa == Descanso::SOMNOLENCIA, Bateria::baja(),
                      Vida::estado().etapa, Vida::estado().edadEtapa(),
                      pideHambre,
                      cantoCompletoEn && ahora - cantoCompletoEn < BITO_RECIEN_CANTO_MS,
                      compania.puedePedido(ahora));
  if (!anterior && mensajes.actual) {
    ++cantidadCarteles;
    if (juego.activo()) juego.cancelar(ahora, false);
    if (mensajes.actual->contexto == SOLO_HAMBRE) {
      Merienda::mutableEscena().marcarFrase();
      Merienda::guardarAvisos();
      ++cantidadHambre;
    }
    if (esPedido(*mensajes.actual)) {
      compania.anotarPedido(ahora);
      ++cantidadPedidos;
    }
    // Los carteles cotidianos se muestran en silencio.
  }
  atenderInspiracion(ahora, ocupado);
  if (sonidoPermitido && !ocupado && !hambriento() && !descanso.velada && !cancionPendiente && !mensajes.actual && AudioBito::disponible() &&
      compania.venceCanto(ahora)) {
    static int hastaCancion = azarEntre(BITO_CANCION_CADA_MIN, BITO_CANCION_CADA_MAX);
    Canto tipo = triste ? CHIRP_SAD : (visible == MUY_CONTENTO ? CHIRP_HAPPY : CHIRP_IDLE);
    if (animo.gesto() == Animo::PIENSA) tipo = CHIRP_CURIOUS;
    const bool puedeCancion = visible == CONTENTO || visible == MUY_CONTENTO;
    static int hastaInventada = BITO_INVENTADA_CADA;
    const bool cancion = puedeCancion && --hastaCancion == 0;
    if (cancion && --hastaInventada <= 0 && cantarInventada(false)) {
      // Si todavía no terminó de componer, canta una de las suyas y prueba la próxima vez.
      hastaInventada = BITO_INVENTADA_CADA;
      hastaCancion = azarEntre(BITO_CANCION_CADA_MIN, BITO_CANCION_CADA_MAX);
      Diario::cancion(), ++cantidadCanciones;
      ++cantidadCantosAutonomos;
      programarCanto(ahora);
      return;
    }
    if (cancion) {
      static Partituras::Turno turno;
      static bool turnoListo = false;
      if (!turnoListo) {
        turno.iniciar(Vida::rasgos().favorito);
        turnoListo = true;
      }
      const int tema = turno.siguienteTema();
      tipo = Canto(TEMA_1 + tema);
      Partituras::pedirVariante(turno.siguienteVariante(tema));
      Partituras::pedirFragmento(false);
      hastaCancion = azarEntre(BITO_CANCION_CADA_MIN, BITO_CANCION_CADA_MAX);
      Diario::cancion(), ++cantidadCanciones;
      if (BITO_FAST_TEST || BITO_DEBUG)
        Serial.printf("Tema espontaneo %d variante %d\n", tema + 1, Partituras::variantePedida());
    } else {
      ++cantidadTrinos;
    }
    AudioBito::cantar(tipo);
    ++cantidadCantosAutonomos;
    programarCanto(ahora);
  }
  if ((BITO_FAST_TEST || BITO_DEBUG) && anterior != mensajes.actual) {
    if (mensajes.actual) Serial.printf("Mensaje: %s\n", mensajes.actual->texto);
    else Serial.printf("Fin del mensaje. Pausa: %u ms\n", unsigned(mensajes.espera));
  }
  if (!mensajes.actual) return;

  const uint32_t edad = ahora - mensajes.desde;
  const uint32_t restante = mensajes.dura - edad;
  const float fase = suave(float(edad < restante ? edad : restante) / BITO_MENSAJE_ANIM_MS);
  cartelY = iround(lerpf(-BITO_CARTEL_ALTO - BITO_CARTEL_COLA, BITO_CARTEL_Y, fase));
}

void dibujarTexto(Adafruit_GFX &g, const LineaMensaje &linea, int arriba) {
  int x = linea.x;
  for (int i = 0; i < linea.cantidad; ++i) {
    const GlifoBito &letra = *linea.letras[i];
    int pixel = 0;
    for (int fila = 0; fila < letra.alto; ++fila) {
      for (int col = 0; col < letra.ancho; ++col, ++pixel) {
        const uint8_t bloque = PIXELES_BITO[letra.offset + pixel / 4];
        const uint8_t tinta = (bloque >> (2 * (pixel % 4))) & 3;
        if (tinta) g.drawPixel(x + letra.x + col, arriba + linea.base + letra.y + fila, C_CARTEL[tinta]);
      }
    }
    x += letra.avance;
  }
}

void dibujarCartel(Adafruit_GFX &g) {
  const int ancho = cartelConCinta ? BITO_CARTEL_CINTA_ANCHO : BITO_CARTEL_ANCHO;
  const int centro = cartelConCinta ? BITO_CARTEL_CINTA_X + BITO_CARTEL_CINTA_ANCHO / 2
                                    : BITO_CENTER_X;
  const int borde = cartelY + BITO_CARTEL_ALTO - 1;
  g.fillRoundRect(centro - ancho / 2, cartelY, ancho,
                  BITO_CARTEL_ALTO, BITO_CARTEL_RADIO, C_CARTEL[0]);
  // La punta del globo lo señala aunque esté a un costado.
  const int punta = clampi(BITO_CENTER_X + lienzo->correVisible, centro - ancho / 2 + 18, centro + ancho / 2 - 18);
  g.fillTriangle(punta - 7, borde, punta + 7, borde, punta, borde + BITO_CARTEL_COLA, C_CARTEL[0]);

  dibujarTexto(g, mensajes.linea, cartelY);
}

Plantas::Copia copiaPlanta;

void dibujarPlanta(Lienzo &g, uint32_t ahora) {
  if (!Merienda::escena().frutaVisible()) return;
  Objetos::Tela tela{g.getBuffer(), g.width(), g.height(), g.origenY};
  Plantas::planta(tela, copiaPlanta, Merienda::escena(), ahora, C_FONDO, C_SOMBRA);
}

// Cartelito de madera que queda en su lugar, y las burbujas de jabón al volver.
void dibujarBano(Lienzo &g, uint32_t ahora) {
  if (!bano.activo()) return;
  Objetos::Tela tela{g.getBuffer(), g.width(), g.height(), g.origenY};
  const float asoma = bano.cartel(ahora);
  if (asoma > 0.01f) {
    const int y = 108 + iround(150.f * (1.f - asoma));
    const uint16_t borde = rgb565(0x7A, 0x4E, 0x2E), madera = rgb565(0xC8, 0x8E, 0x56);
    g.fillEllipse(BITO_CENTER_X, BITO_SOMBRA_Y + 1, iround(34.f * asoma), 5, C_SOMBRA);
    if (y < BITO_SOMBRA_Y) {
      g.fillRect(BITO_CENTER_X - 7, y, 14, BITO_SOMBRA_Y - y, borde);
      g.fillRect(BITO_CENTER_X - 5, y, 10, BITO_SOMBRA_Y - y, madera);
    }
    g.fillRoundRect(BITO_CENTER_X - 82, y, 164, 52, 10, borde);
    g.fillRoundRect(BITO_CENTER_X - 79, y + 3, 158, 46, 8, madera);
    g.fillRoundRect(BITO_CENTER_X - 73, y + 8, 146, 36, 6, C_CARTEL[0]);
    dibujarTexto(g, cartelBano, y + 10);
    for (int lado = -1; lado <= 1; lado += 2)
      g.fillCircle(BITO_CENTER_X + lado * 76, y + 26, 2, borde);
  }
  if (bano.fase != Bano::LAVADO) return;
  const float t = float(ahora - bano.desde) / 1000.f;
  for (int i = 0; i < 10; ++i) {
    // Salen de las dos manos, suben y se rompen.
    const float u = t - 0.3f - 0.55f * float(i);
    if (u <= 0.f || u >= 2.2f) continue;
    const float lado = i & 1 ? 1.f : -1.f, manoY = juego.cuerpoY(158.f);
    Juegos::Objeto o;
    o.r = float(5 + (i * 5) % 7) * Juegos::suave(u / 0.5f);
    o.x = BITO_CENTER_X + lado * (juego.escala * 84.f + 6.f + 7.f * u) + 3.f * sinf(u * 4.f + float(i));
    o.y = manoY - 34.f * u;
    o.rompe = clampf((u - 1.8f) / 0.4f, 0.f, 1.f);
    Objetos::burbuja(tela, o, 1.f);
  }
}

// Una vez por cuadro. BITO se corre a la izquierda mientras haya planta.
void acomodarBito() {
  const bool planta = Merienda::escena().frutaVisible() && !descanso.dormido() &&
                      Vida::estado().etapa != Vida::HUEVO;
  // Para contestar se corre a la izquierda y deja lugar a los números.
  const bool contesta = preguntar.activo && preguntar.ficha != Preguntar::NOMBRE;
  ladoPregunta += ((contesta ? 1.f : 0.f) - ladoPregunta) * 0.22f;
  if (!contesta && ladoPregunta < 0.02f) ladoPregunta = 0.f;
  ladoNave += ((nave.activa() ? 1.f : 0.f) - ladoNave) * 0.22f;
  if (!nave.activa() && ladoNave < 0.02f) ladoNave = 0.f;
  corrimiento += ((planta && !preguntar.activo ? -24.f - 4.f * (crecimiento.escala - 75) / 25.f : 0.f) - corrimiento) * 0.1f;
  if (!planta && corrimiento > -0.5f) corrimiento = 0.f;
  lienzo->corre = iround(corrimiento) + iround(lerpf(ocupacion.x, -64.f, ladoPregunta)) + bano.lugar(ultimoCuadro) +
                  iround(tormenta.corrida(ultimoCuadro) * (crecimiento.escala < 90 ? 52.f : 34.f));
  static_assert(Tormenta::Copia::ANCHO * Tormenta::Copia::ALTO <= Plantas::Copia::ANCHO * Plantas::Copia::ALTURA,
                "Las nubes deben entrar en la copia de la planta");
  copiaNubes.pixeles = planta ? nullptr : copiaPlanta.pixeles;
  if (tormenta.activa()) copiaPlanta.planta = 0;
  copiaNubes.renovar(tormenta, ultimoCuadro, C_FONDO);
  lienzo->correVisible = bano.ausente() ? 0 : lienzo->corre;
  if (planta) copiaPlanta.renovar(Merienda::escena(), ultimoCuadro, C_FONDO, C_SOMBRA);
  Merienda::mutableEscena().bocaX = BITO_CENTER_X + lienzo->corre;
  Merienda::mutableEscena().bocaY = BITO_SOMBRA_Y - (BITO_SOMBRA_Y - 168) * int(crecimiento.escala) / 100;
}

void dibujarJuego(Lienzo &g) {
  Objetos::dibujar({g.getBuffer(), g.width(), g.height(), g.origenY}, juego.tipo, poseJuego, C_SOMBRA);
}

void dibujarBito(Lienzo &g, const Pose &p) {
  g.fillScreen(C_FONDO);
  if (poseJuego.detras) dibujarJuego(g);
  if (regalo.activo()) {
    Objetos::Tela tela{g.getBuffer(), g.width(), g.height(), g.origenY};
    float mx, my;
    manosDe(p, mx, my);
    Regalos::lineas(tela, regalo, ultimoCuadro, mx, my - 40.f * float(crecimiento.escala) / 100.f);
  }
  if (tormenta.activa()) {
    Objetos::Tela tela{g.getBuffer(), g.width(), g.height(), g.origenY};
    Tormenta::dibujarFondo(tela, tormenta, ultimoCuadro, &copiaNubes, C_FONDO);
  }

  const float cx = float(BITO_CENTER_X) + p.bodyDX;
  const float dy = p.bodyDY;
  const float sx = p.squashX;
  const float sy = p.squashY;

  g.fillEllipse(BITO_CENTER_X, BITO_SOMBRA_Y, iround(68.f * p.sombra), iround(8.f * p.sombra),
                C_SOMBRA);
  // La sombra queda en el piso.
  g.alza = iround(nave.levanta());

  dibujarPie(g, iround(bitoX(86.f, 0.f)), iround(bitoY(202.f, 0.f) - 9.f * p.pisotonIzq));
  dibujarPie(g, iround(bitoX(154.f, 0.f)), iround(bitoY(202.f, 0.f) - 9.f * p.pisoton));

  dibujarBrazo(g, -1.f, p, cx);
  dibujarBrazo(g, 1.f, p, cx);

  const float talloX = cx;
  const float talloY = bitoY(68.f, dy);
  const float caida = p.hojaCaida;
  const float brote = nacimiento.presentando ?
      suave((float(Vida::estado().edadEtapa()) - 420.f) / 1350.f) : 1.f;
  const float vaiven = p.hojaVaiven;
  const float izqX = bitoX(lerpf(93.f + Vida::rasgos().hoja, 78.f, caida), p.bodyDX) + vaiven + p.hojaAgite + juegoHoja;
  float izqY = bitoY(lerpf(25.f, 56.f, caida), dy) + caida * 2.f;
  const float derX = bitoX(lerpf(155.f, 174.f, caida), p.bodyDX) + vaiven - p.hojaAgite * 0.75f;
  float derY = bitoY(lerpf(40.f - Vida::rasgos().hoja, 66.f, caida), dy) + caida * 2.f;
  if (mensajes.actual) {
    // Flexionar solo las puntas al saltar debajo del globo.
    const float limite = cartelY + BITO_CARTEL_ALTO + BITO_CARTEL_COLA + 3;
    izqY = fmaxf(izqY, limite);
    derY = fmaxf(derY, limite);
  }
  capsula(g, talloX, talloY + 6.f, talloX, talloY - 4.f, 2.2f, C_HOJA2);
  if (brote > .02f) {
    hoja(g, talloX, talloY, lerpf(talloX, izqX, brote), lerpf(talloY, izqY, brote), 9.5f * brote, C_HOJA, C_HOJA2);
    hoja(g, talloX, talloY, lerpf(talloX, derX, brote), lerpf(talloY, derY, brote), 8.2f * brote, C_HOJA, C_HOJA2);
  }

  const float cabezaY = bitoY(118.f, dy);
  const float panzaCuerpoY = bitoY(160.f, dy);
  g.fillEllipse(iround(cx), iround(cabezaY), iround(74.f * sx), iround(62.f * sy),
                C_CONTORNO);
  g.fillEllipse(iround(cx), iround(panzaCuerpoY), iround(76.f * sx),
                iround(52.f * sy), C_CONTORNO);
  g.fillEllipse(iround(cx), iround(cabezaY), iround(71.f * sx), iround(59.f * sy),
                C_CUERPO);
  g.fillEllipse(iround(cx), iround(panzaCuerpoY), iround(73.f * sx),
                iround(49.f * sy), C_CUERPO);

  g.fillEllipse(iround(cx), iround(bitoY(178.f, dy)), 40, 21, C_PANZA);

  g.fillEllipse(iround(bitoX(73.f, p.bodyDX + p.miradaX * 0.3f)),
                iround(bitoY(140.f, dy + p.miradaY * 0.3f)), 11 + iround(5.f * p.rubor),
                6 + iround(3.f * p.rubor), C_MEJILLA);
  g.fillEllipse(iround(bitoX(167.f, p.bodyDX + p.miradaX * 0.3f)),
                iround(bitoY(140.f, dy + p.miradaY * 0.3f)), 11 + iround(5.f * p.rubor),
                6 + iround(3.f * p.rubor), C_MEJILLA);

  const float ojoY = bitoY(119.f, dy + p.miradaY);
  const float ojoIX = bitoX(87.f, p.bodyDX + p.miradaX);
  const float ojoDX = bitoX(153.f, p.bodyDX + p.miradaX);
  const EstiloOjo estilo = estiloDe(p);

  if (p.cejaPlana > 0.25f || p.cejaTriste > 0.2f || p.enojo > 0.05f) {
    dibujarCejas(g, ojoIX, ojoY, -1.f, p);
    dibujarCejas(g, ojoDX, ojoY, 1.f, p);
  }

  if (estilo == OJO_FELIZ && p.ojoAbierto > 0.35f) {
    dibujarOjoFeliz(g, ojoIX, ojoY);
    dibujarOjoFeliz(g, ojoDX, ojoY);
  } else if (estilo == OJO_LLANTO && p.ojoAbierto > 0.35f) {
    dibujarOjoLlanto(g, ojoIX, ojoY, -1.f);
    dibujarOjoLlanto(g, ojoDX, ojoY, 1.f);
  } else {
    dibujarOjoOval(g, ojoIX, ojoY, p.ojoAbierto, p.miradaX, p.miradaY,
                   p.brilloHumedo > 0.4f, p.asombro);
    // Al despertarse por movimiento, entreabrir primero un solo ojo.
    float aperturaDerecha = p.ojoAbierto;
    if (descanso.vigilia && descanso.despertando && reaccion == REACCION_NADA)
      aperturaDerecha *= suave((float(ultimoCuadro - descanso.desde) - 2100.f) / 850.f);
    dibujarOjoOval(g, ojoDX, ojoY, aperturaDerecha, p.miradaX, p.miradaY,
                   p.brilloHumedo > 0.4f, p.asombro);
  }

  dibujarBoca(g, cx + p.miradaX * 0.35f, bitoY(151.f, dy + p.miradaY * 0.25f), p);

  for (int i = 0; i < 2; ++i) {
    if (!gotas[i].activa) continue;
    dibujarLagrima(g, gotas[i].x, gotas[i].y, gotas[i].escala);
  }
}

bool reservarLienzo() {
  lienzo = new Lienzo(PANTALLA, PANTALLA);
  if (lienzo && lienzo->getBuffer()) {
    lienzoCompleto = true;
    lienzoListo = true;
    Serial.println("Lienzo 240x240");
    return true;
  }
  delete lienzo;
  lienzo = new Lienzo(PANTALLA, FRANJA_ALTO);
  if (lienzo && lienzo->getBuffer()) {
    lienzoCompleto = false;
    lienzoListo = true;
    Serial.println("Lienzo por franjas 240x40");
    return true;
  }
  delete lienzo;
  lienzo = nullptr;
  lienzoListo = false;
  Serial.println("Sin memoria para el lienzo");
  return false;
}

void dibujarDebug(Adafruit_GFX &g) {
  if (!BITO_DEBUG || BITO_DEBUG_EXPRESSIONS) return;
  const PuntoToque &p = contacto.posicion;
  const bool hayHistorial = historialToques[0][0] != '\0';
  if (toqueAbajoAntes || (hayHistorial && ultimoCuadro - ultimaSuelta < 1000)) {
    const uint16_t amarillo = rgb565(255, 222, 0);
    g.fillCircle(p.x, p.y, 6, C_CARA);
    g.drawFastHLine(p.x - 5, p.y, 11, amarillo);
    g.drawFastVLine(p.x, p.y - 5, 11, amarillo);
  }
  g.setTextSize(2);
  g.setTextColor(C_BLANCO);
  g.setCursor(4, 3);
  if (!toqueAbajoAntes && !hayHistorial) {
    g.print("TOQUE");
    return;
  }
  const char *zona = p.enCabeza() ? "CABEZA" : (p.enPanza() ? "PANZA" : "OTRA");
  g.print(toqueAbajoAntes && contacto.resultado == REACCION_NADA ? zona : nombreToque());
  g.setTextSize(1);
  g.setCursor(138, 7);
  g.print(p.x);
  g.print(',');
  g.print(p.y);
  g.print(" F");
  g.print(felicidad);
}

// Copia opcional del último cuadro enviado. Si no cabe, usar el envío completo.
uint16_t *cuadroAnterior = nullptr;

void digitoHora(Adafruit_GFX &g, int x, int cifra, uint16_t color) {
  // Segmentos a..g, celda fija de 38 × 60.
  static const uint8_t patrones[] = {0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};
  static const uint8_t segmentos[][4] = {
    {3,0,32,8}, {30,4,8,25}, {30,31,8,25}, {3,52,32,8},
    {0,31,8,25}, {0,4,8,25}, {3,26,32,8}
  };
  for (int i = 0; i < 7; ++i) {
    if (!(patrones[cifra] & (1 << i))) continue;
    const auto &s = segmentos[i];
    g.fillRoundRect(x + s[0], 90 + s[1], s[2], s[3], 4, color);
  }
}

void dibujarHora(Adafruit_GFX &g) {
  g.fillScreen(C_FONDO);
  for (int i = 0; i < 2; ++i) {
    const int x = 22 + 113 * i;
    const int valor = i ? editor.minuto : editor.hora;
    const bool activo = editor.campo == (i ? EditorHora::MINUTOS : EditorHora::HORAS);
    const uint16_t color = activo ? C_CUERPO : C_PANZA;
    digitoHora(g, x, valor / 10, color);
    digitoHora(g, x + 45, valor % 10, color);
    if (activo) g.fillRoundRect(x + 20, 161, 43, 5, 2, color);
  }
  g.fillCircle(120, 108, 5, C_PANZA);
  g.fillCircle(120, 132, 5, C_PANZA);
}

void actualizarCinta(uint32_t ahora) {
  const bool quiere = Carga::visible() && !preguntar.activo;
  const bool cartelAncho = mensajes.actual && Vida::estado().etapa != Vida::HUEVO &&
                           !mensajes.cabe(mensajes.actual->texto, true);
  if (mensajes.actual && Vida::estado().etapa != Vida::HUEVO) {
    cartelConCinta = quiere && !cartelAncho;
    mensajes.acomodar(cartelConCinta);
  } else cartelConCinta = false;
  Cinta::actualizar(cinta, ahora, Carga::mostrado(), quiere && !cartelAncho);
  mostrarCinta = cinta.dibujar;
}

void atenderCargaCompleta(uint32_t ahora) {
  if (bano.activo() || enEscena() || ocupacion.leyendo()) return;  // festeja después
  if (!Carga::consumirCelebracion()) return;
  if (descanso.dormido() || !sonidoPermitido || segundosLocales < 0) return;
  if (Vida::estado().etapa == Vida::HUEVO) {
    ultimoMimo = Vida::estado().edadMs;
    return;
  }
  if (nacimiento.presentando) return;
  pedirEmocion(MUY_CONTENTO, ahora);
  celebraCargaHasta = ahora + BITO_CARGA_CELEBRA_MS;
  AudioBito::cantar(CHIRP_HAPPY, true);
  mensajes.pedirExacta(FRASE_ENERGIA, ahora, Carga::visible());
}

void presentarCuadro() {
  if (!lienzoListo) return;
  const int alto = lienzoCompleto ? PANTALLA : FRANJA_ALTO;
  acomodarBito();
  const int corre = lienzo->corre;
  for (int y = 0; y < PANTALLA; y += alto) {
    lienzo->origenY = y;
    lienzo->corre = 0;
    if (editor.abierto()) dibujarHora(*lienzo);
    else if (menu.abierto) {
      Objetos::Tela tela{lienzo->getBuffer(), lienzo->width(), lienzo->height(), lienzo->origenY};
      Menu::dibujar(tela, menu);
    }
    else if (preguntar.activo && preguntar.tecnica) {
      lienzo->fillScreen(C_FONDO);
      Objetos::Tela tela{lienzo->getBuffer(), lienzo->width(), lienzo->height(), lienzo->origenY};
      dibujarTecnica(tela);
    }
    else if (Vida::estado().etapa == Vida::HUEVO) {
      lienzo->fillScreen(C_FONDO);
      const uint32_t edad = Vida::estado().edadMs;
      Cascaron::dibujar(*lienzo, edad, ultimoMimo ? edad - ultimoMimo : 1100, descanso.dormido(),
                        C_CUERPO, C_PANZA, C_CONTORNO, C_SOMBRA,
                        Vida::plazoNacer(Vida::estado().cuidados));
    } else {
      lienzo->escala = iround(lerpf(lerpf(float(crecimiento.escala), 62.f, ladoPregunta), float(Nave::ESCALA), ladoNave));
      lienzo->corre = corre;
      if (bano.ausente()) lienzo->fillScreen(C_FONDO);
      else dibujarBito(*lienzo, poseVisible);
      lienzo->escala = 100;
      lienzo->corre = lienzo->alza = 0;
      if (nave.activa() || bengala.activa()) {
        Objetos::Tela tela{lienzo->getBuffer(), lienzo->width(), lienzo->height(), lienzo->origenY};
        dibujarJuegosMenu(tela);
      }
      dibujarBano(*lienzo, ultimoCuadro);
      if (ocupacion.leyendo()) {
        const float e = float(crecimiento.escala) / 100.f;
        Objetos::Tela tela{lienzo->getBuffer(), lienzo->width(), lienzo->height(), lienzo->origenY};
        Ocupacion::dibujarLibro(tela, ocupacion, ultimoCuadro, float(BITO_CENTER_X + corre) + poseVisible.bodyDX * e,
                                float(BITO_SOMBRA_Y) - 2.f * e, e, poseVisible.bodyDY, C_CUERPO, C_CONTORNO);
      }
      if (preguntar.activo) {
        Objetos::Tela tela{lienzo->getBuffer(), lienzo->width(), lienzo->height(), lienzo->origenY};
        // Aparece cuando BITO ya se corrió.
        if (ladoPregunta > 0.6f)
          Preguntar::dibujar(tela, preguntar.ficha, valorPregunta, unidadPregunta, ultimoCuadro - preguntar.desde,
                              preguntar.plan);
      } else dibujarPlanta(*lienzo, ultimoCuadro);
      if (!poseJuego.detras) dibujarJuego(*lienzo);
      if (tormenta.activa()) {
        const float e = float(crecimiento.escala) / 100.f;
        Objetos::Tela tela{lienzo->getBuffer(), lienzo->width(), lienzo->height(), lienzo->origenY};
        Tormenta::dibujarFrente(tela, tormenta, ultimoCuadro, float(BITO_CENTER_X + corre) + poseVisible.bodyDX * e,
                                float(BITO_SOMBRA_Y) - (float(BITO_SOMBRA_Y) - bitoY(58.f, poseVisible.bodyDY)) * e,
                                72.f * e);
      }
      if (regalo.activo()) {
        Objetos::Tela tela{lienzo->getBuffer(), lienzo->width(), lienzo->height(), lienzo->origenY};
        float mx, my;
        manosDe(poseVisible, mx, my);
        Regalos::dibujar(tela, regalo, ultimoCuadro, mx, my, C_SOMBRA, &siluetaRegalo);
      }
      if (nacimiento.presentando)
        Cascaron::dibujar(*lienzo, Vida::estado().edadMs, 1100, false,
                          C_CUERPO, C_PANZA, C_CONTORNO, C_SOMBRA);
      if (y == 0 && mensajes.actual) dibujarCartel(*lienzo);
      else dibujarDebug(*lienzo);
    }
    if (mostrarCinta && !menu.abierto) Cinta::dibujar(*lienzo, cinta, ultimoCuadro, C_FONDO);
    uint16_t *pixels = lienzo->getBuffer();
    if (!cuadroAnterior || refrescoCompleto) {
      lcd.drawRGBBitmap(0, y, pixels, PANTALLA, alto);
      if (cuadroAnterior) memcpy(cuadroAnterior, pixels, PANTALLA * alto * sizeof(uint16_t));
      continue;
    }
    lcd.startWrite();
    for (int fila = 0; fila < alto; ++fila) {
      uint16_t *actual = pixels + fila * PANTALLA;
      uint16_t *previo = cuadroAnterior + fila * PANTALLA;
      if (!memcmp(actual, previo, PANTALLA * sizeof(uint16_t))) continue;
      int inicio = 0, fin = PANTALLA - 1;
      while (actual[inicio] == previo[inicio]) ++inicio;
      while (actual[fin] == previo[fin]) --fin;
      const int ancho = fin - inicio + 1;
      memcpy(previo + inicio, actual + inicio, ancho * sizeof(uint16_t));
      lcd.setAddrWindow(inicio, fila, ancho, 1);
      lcd.writePixels(actual + inicio, ancho);
    }
    lcd.endWrite();
  }
  refrescoCompleto = false;
}

void setup() {
  Serial.begin(115200);
  pinMode(BOTON_MAS, INPUT_PULLUP);
  pinMode(BOTON_MENOS, INPUT_PULLUP);
  pinMode(LUZ, OUTPUT);
  digitalWrite(LUZ, LOW);
  pinMode(CS_SD, OUTPUT);
  digitalWrite(CS_SD, HIGH);
  pinMode(BITO_PA_CTRL, OUTPUT);
  digitalWrite(BITO_PA_CTRL, LOW);
  Arranque::iniciar();
  Bateria::iniciar();
  Carga::iniciar();
  const bool recuperando = Bateria::bloqueada();
  Vida::iniciar(Arranque::causa == ESP_RST_POWERON, Arranque::retenida);
  Diario::iniciar(Vida::estado().id, Vida::estado().cuidados, !Arranque::retenida, Vida::puedeGuardar());
  Partituras::iniciar(Vida::estado().id, Vida::puedeGuardar());
  Merienda::iniciar(Vida::estado().id, Vida::puedeGuardar(), Vida::estado().actividadMs,
                   Vida::estado().etapa);
  Merienda::mutableEscena().azar = azarEntre;
  Recuerdos::iniciar(Vida::estado().id, Vida::puedeGuardar());
  felicidad = Vida::felicidadInicial();
  if (recuperando) {
    Bateria::esperarRecarga();
    Vida::actualizar(false, felicidad);
  }
  emocion = emocionDesdeFelicidad(felicidad);
  const auto &paleta = Vida::paletas[Vida::rasgos().color];
  C_CUERPO = colorPiel(paleta.piel);
  C_CONTORNO = colorPiel(paleta.borde);
  C_PANZA = colorPiel(paleta.panza);
  C_MEJILLA = colorPiel(paleta.mejilla);

  SPI.begin(CLK_LCD, 16, MOSI_LCD, CS_LCD);
  lcd.init(240, 240);
  lcd.setRotation(2);
  lcd.fillScreen(C_FONDO);

  if (!reservarLienzo()) return;

  if (esp_reset_reason() != ESP_RST_DEEPSLEEP) reloj.marca = 0;
  segundosLocales = reloj.segundoDelDia(sistemaMs());
  if (segundosLocales < 0) editor.abrir(-1, millis(), false);
  descanso.actualizar(segundosLocales, millis(), false);
  if (recuperando && descanso.dormido()) descanso.oscuro = true;
  actualizarCrecimiento(millis());
  poseVisible = descanso.dormido() ? poseDormida(0) : poseDe(emocion);
  poseDesde = poseVisible;
  presentarCuadro();
  editor.redibujar = false;
  ponerLuz(descanso.conLuz(millis()) ? Brillo::PLENO : 0);

  touchListo = iniciarTouch();
  Suspension::iniciar();
  AudioBito::iniciar();
  if (lienzoCompleto) {
    const size_t bytes = PANTALLA * PANTALLA * sizeof(uint16_t);
    cuadroAnterior = static_cast<uint16_t *>(malloc(bytes));
    if (cuadroAnterior) memcpy(cuadroAnterior, lienzo->getBuffer(), bytes);
    copiaPlanta.pixeles = static_cast<uint16_t *>(
        malloc(Plantas::Copia::ANCHO * Plantas::Copia::ALTURA * sizeof(uint16_t)));
  }
  if (AudioBito::disponible())
    Serial.println("Serie: a-g cantos, h i j temas, k-q variantes 2 a 8 del tema 1");
  modoDemo = !touchListo;
  if (modoDemo) {
    Serial.println("Sin tactil: no se puede confirmar la hora. Revisar CST816 y reiniciar.");
    proximoDemo = millis() + DEMO_MS;
  } else if (BITO_DEBUG_EXPRESSIONS) {
    Serial.println("Diagnostico: un toque recorre las expresiones");
  } else {
    Serial.println("Caricia en la cabeza, deslizar la panza, toque simple");
    Serial.println("Serie: 1 muy triste, 2 triste, 3 serio, 4 contento, 5 muy contento");
    Serial.println("Serie: ~R~ reinicia, ~N~ huevo nuevo");
  }

  const uint32_t ahora = millis();
  ultimoCuadro = ahora;
  ultimaInteraccion = ahora;
  ultimoPasoRegreso = ahora;
  emocion = emocionDesdeFelicidad(felicidad);
  if (!descanso.dormido()) poseVisible = poseDe(emocion);
  respiroDesde = ahora;
  cicloRespiroMs = azarEntre(BITO_RESPIRO_MIN_MS, BITO_RESPIRO_MAX_MS);
  proximoParpadeo = ahora + azarEntre(BITO_PARPADEO_ESPERA_MIN_MS, BITO_PARPADEO_ESPERA_MAX_MS);
  proximaCuriosidad = ahora + esperaCuriosidad();
  proximoGesto = ahora + esperaGesto();
  mensajes.programar(ahora, azarEntre);
  programarCanto(ahora);
  juego.semilla = uint32_t(Vida::estado().id) ^ 0xA5A5u;
  tormenta.semilla = esp_random() | 1u;
  juego.programar(ahora, BITO_JUEGO_MIN_MS, BITO_JUEGO_MAX_MS);
  if (!descanso.dormido() && Vida::estado().etapa != Vida::HUEVO)
    compania.entrarVigilia(Vida::estado().actividadMs, ahora, azarEntre);
  if (BITO_FAST_TEST || BITO_DEBUG)
    Serial.printf("Primer mensaje en %u ms, duracion %u ms\n",
                  unsigned(mensajes.espera), unsigned(BITO_MENSAJE_MS));
  Serial.printf("Heap %u bloque %u\n", unsigned(ESP.getFreeHeap()),
                unsigned(ESP.getMaxAllocHeap()));
}

void reprogramarEscena(uint32_t ahora) {
  mensajes.programar(ahora, azarEntre);
  programarCanto(ahora);
  proximaCuriosidad = ahora + esperaCuriosidad();
  proximoGesto = ahora + esperaGesto();
  proximoParpadeo = ahora + azarEntre(BITO_PARPADEO_ESPERA_MIN_MS, BITO_PARPADEO_ESPERA_MAX_MS);
  ultimoCuadro = ahora - CUADRO_MS;
}

void cambiarRutina(uint32_t ahora, bool ajuste, bool dormia) {
  if (descanso.dormido()) {
    Suspension::terminarPrueba();
    ensayoPensativo = false;
    juegoHoja = 0.f;
    animo.programar(ahora, azarEntre);
    // Solo el cruce natural de las 22 tiene transición. Al confirmar una
    // hora nocturna el primer cuadro ya debe ser el de reposo.
    poseDesde = ajuste ? poseDormida(0) : poseVisible;
    poseDesde.canto = poseDesde.llanto = poseDesde.brilloHumedo = 0.f;
    poseDesde.ojoLlanto = poseDesde.cejaTriste = 0.f;
    poseDesde.bocaAbierta = poseDesde.lengua = 0.f;
    mensajes.actual = nullptr;
    gesto = GESTO_NADA;
    reaccion = REACCION_NADA;
    juego.cancelar(ahora, true);
    poseJuego = {};
    juegoPendienteToque = false;
    bano.cancelar();
    // De noche o en la siesta no sigue. La próxima se sortea de nuevo al despertar.
    tormenta.fase = Tormenta::NADA;
    tormenta.programada = false;
    regalo.olvidar();
    ocupacion.olvidar();
    preguntar.cerrar();
    nave.cerrar();
    bengala.cerrar();
    juegoPedido = false;
    Diario::guardar();
    // Si despierta al mediodía sin haber ido, que elija otro momento.
    if (!bano.hecho) bano.momento = -1;
    saludoPendiente = false;
    quietud.olvidar();
    momento.programar(ahora, azarEntre);
    cancionPendiente = false;
    compania.salirVigilia();
    Merienda::mutableEscena().ocultar(ahora);
    curiosidad = CUR_NADA;
    miradaActualX = miradaPedidoX = miradaActualY = miradaPedidoY = 0.f;
    tiltActual = tiltPedido = hojaVaiven = 0.f;
    saltando = enTransicion = parpadeando = generarGotas = false;
    saltosRestantes = 0;
    gotas[0] = gotas[1] = {};
    consumirContacto = toqueAbajoAntes;
    ultimoCuadro = ahora - CUADRO_MS;
    return;
  }
  if (dormia) {
    refrescoCompleto = true;
    ultimaInteraccion = ultimoPasoRegreso = respiroDesde = ahora;
    emocion = emocionDesdeFelicidad(felicidad);
    if (!descanso.vigilia)
      compania.entrarVigilia(Vida::estado().actividadMs, ahora, azarEntre);
    programarJuego(ahora);
  }
  if (ajuste || dormia || !sonidoPermitido) reprogramarEscena(ahora);
  else {
    proximaCuriosidad = ahora + esperaCuriosidad();
    proximoGesto = ahora + esperaGesto();
  }
  if (descanso.etapa == Descanso::SOMNOLENCIA) proximoGesto = ahora + 12000;
}

void reposoCritico() {
  ensayoPensativo = false;
  animo.programar(millis(), azarEntre);
  ponerLuz(0);
  AudioBito::habilitar(false);
  sonidoPermitido = false;
  Suspension::terminarPrueba();
  validarDespertar = false;
  while (!AudioBito::pausar()) {
    AudioBito::actualizar(millis());
    delay(5);
  }
  Bateria::esperarRecarga();
  AudioBito::reanudar();
  const uint32_t ahora = millis();
  segundosLocales = reloj.segundoDelDia(sistemaMs());
  editor = EditorHora{};
  toqueAbajoAntes = false;
  toqueSoltarCuenta = 0;
  if (segundosLocales < 0) editor.abrir(-1, ahora, false);
  descanso.actualizar(segundosLocales, ahora, true);
  descanso.oscuro = descanso.dormido();
  gesto = GESTO_NADA;
  reaccion = REACCION_NADA;
  saltando = enTransicion = false;
  saltosRestantes = 0;
  gotas[0] = gotas[1] = {};
  refrescoCompleto = true;
  cambiarRutina(ahora, true, true);
}

void actualizarNacimiento(uint32_t ahora, bool nacio, bool editando) {
  const auto &f = Vida::estado();
  if (f.etapa >= Vida::JUVENTUD) return;
  const bool visible = !editando && !editor.abierto() && !descanso.dormido();
  const auto sonido = nacimiento.actualizar(f.edadMs, nacio, visible,
                                            sonidoPermitido && !Bateria::baja(),
                                            Vida::plazoNacer(f.cuidados));
  if (nacio) {
    consumirContacto = toqueAbajoAntes;
    Merienda::desdeCero(Vida::estado().actividadMs);
    Recuerdos::iniciar(Vida::estado().id, Vida::puedeGuardar());
    reprogramarEscena(ahora);
    refrescoCompleto = true;
    Serial.printf("Nacimiento: inicio_ms=%u demora_ms=%llu animacion=%d\n",
                  unsigned(Vida::NACER_MS), (unsigned long long)f.edadEtapa(), nacimiento.presentando);
  }
  if (sonido == Vida::Secuencia::TOC) AudioBito::cantar(GOLPECITO);
  if (sonido == Vida::Secuencia::LLAMADA) AudioBito::cantar(DESDE_HUEVO, true);
  if (sonido == Vida::Secuencia::MOTIVO) AudioBito::cantar(PRIMER_MOTIVO, true);
}

void actualizarCrecimiento(uint32_t ahora) {
  const auto &f = Vida::estado();
  const bool visible = !editor.abierto() && segundosLocales >= 0 && !bano.activo() && !enEscena() && !ocupacion.leyendo() &&
                       descanso.etapa != Descanso::NOCHE && !descanso.siesta && !descanso.despertando;
  const int previo = crecimiento.oro;
  if (crecimiento.actualizar(ahora, f.etapa, f.transformacionPendiente(), visible))
    Vida::presentada();
  const int oro = crecimiento.oro;
  if (oro != previo) {
    C_HOJA = rgb565(181 + 74 * oro / 100, 233 - 26 * oro / 100, 102 - 13 * oro / 100);
    C_HOJA2 = rgb565(149 + 65 * oro / 100, 215 - 70 * oro / 100, 78 - 46 * oro / 100);
  }
}

void loop() {
  if (!lienzoListo) return;
  if (!Bateria::bloqueada())
    Bateria::actualizar(nivelLuz > 0, digitalRead(BITO_PA_CTRL));
  Carga::actualizar(millis(), digitalRead(BITO_PA_CTRL), uint8_t(nivelLuz));
  if (Bateria::bloqueada()) {
    nacimiento = {};
    Vida::actualizar(false, felicidad);
    Diario::guardar();
    reposoCritico();
    Vida::actualizar(false, felicidad);
    return;
  }
  const bool editando = editor.abierto();
  const bool nacio = Vida::actualizar(!editando && !descanso.dormido(), felicidad);
  if (nacio) consumirContacto = toqueAbajoAntes;
  const uint32_t ahora = millis();
  Diario::actualizar(ahora);
  if (ahora - cuadrosDesde >= 1000) {
    cuadrosPorSegundo = (cuadros - cuadrosMarca) * 1000 / (ahora - cuadrosDesde);
    cuadrosMarca = cuadros;
    cuadrosDesde = ahora;
  }
  // Pedida desde el menú, el movimiento no la corta hasta que se apaga la luz.
  if (siestaPedida && descanso.dormido() && !descanso.conLuz(ahora)) siestaPedida = false;
  segundosLocales = reloj.segundoDelDia(sistemaMs());
  if (segundosLocales < 0) reloj.marca = 0;
  editor.actualizar(ahora, digitalRead(BOTON_MAS) == LOW, digitalRead(BOTON_MENOS) == LOW,
                    toqueAbajoAntes, segundosLocales);
  // Los botones y el ajuste de hora también cuentan como contacto.
  if (editor.abierto() || digitalRead(BOTON_MAS) == LOW || digitalRead(BOTON_MENOS) == LOW)
    registrarContacto(ahora);
  // Dar prioridad al último contacto antes de decidir si vence la vigilia.
  const bool toqueAtendido = editor.abierto() || descanso.vigilia;
  if (toqueAtendido && !nacio) actualizarToque(ahora);
  atenderNoche(ahora);
  const bool permitir = editor.permiteAudio(segundosLocales) || (descanso.velada && !editor.abierto());
  AudioBito::habilitar(permitir);
  const bool dormia = descanso.dormido();
  if (!editor.abierto() && descanso.actualizar(segundosLocales, ahora, editando))
    cambiarRutina(ahora, editando, dormia);
  // Volver a consultar la hora antes de mostrar nada: puede haber amanecido
  // durante la suspensión o la comprobación del movimiento.
  if (validarDespertar) {
    validarDespertar = false;
    if (descanso.siesta) {
      registrarContacto(ahora);
      // Si lo despertó el «+», que además reciba su regalo.
      if (BITO_REGALOS && digitalRead(BOTON_MAS) == LOW && digitalRead(BOTON_MENOS) == HIGH) {
        regalo.pedir();
        pulsador.anular();
      } else if (digitalRead(BOTON_MENOS) == LOW && digitalRead(BOTON_MAS) == HIGH) {
        menu.abrir(ahora);
        pulsaMenos.anular();
      }
    }
    else if (!editor.abierto() && descanso.agitar(ahora)) cambiarRutina(ahora, false, true);
  }
  if (!editor.abierto() && descanso.dormirse(ahora)) cambiarRutina(ahora, false, false);
  sonidoPermitido = permitir;
  AudioBito::actualizar(ahora);
  actualizarNacimiento(ahora, nacio, editando);
  {
    if (editor.abierto() || descanso.dormido() || Vida::estado().etapa == Vida::HUEVO ||
        nacimiento.presentando)
      Merienda::mutableEscena().ocultar(ahora);
    else {
      const bool libre = reaccion == REACCION_NADA && !saltando && !enTransicion &&
                         !animo.activo() && gesto == GESTO_NADA &&
                         !bano.activo() && !momento.activo() && !enEscena() && !ocupacion.leyendo() && !cancionPendiente &&
                         !descanso.velada &&
                         !descanso.cabeceando && !saludoPendiente && AudioBito::permiteAutomatico(ahora);
      const Merienda::Fase previa = Merienda::escena().fase;
      Merienda::mutableEscena().actualizar(ahora, Vida::estado().actividadMs, Vida::estado().etapa, libre);
      if (previa != Merienda::CRECE && Merienda::escena().fase == Merienda::CRECE) {
        Merienda::guardarAvisos();
        // Trina cada vez que aparece la planta, en cualquier modo.
        if (sonidoPermitido && !Bateria::baja()) {
          AudioBito::cantar(AVISO_MACETA);
          ++cantidadMaceta;
        }
      }
      if (previa == Merienda::COMIDA && Merienda::escena().fase == Merienda::CALMA && !mensajes.actual) {
        mensajes.pedirExacta(FRASE_FRUTA, ahora, Carga::visible(), 12000);
        ++cantidadCarteles;
      }
      if (previa != Merienda::ESPERA && Merienda::escena().fase == Merienda::ESPERA && toqueAbajoAntes)
        frutaBloqueada = true;
      if (Merienda::escena().comidaNueva) {
        Merienda::guardarSiCome();
        ajustarFelicidad(8);
        Vida::cuidado();
        AudioBito::cantar(CHIRP_HAPPY, true);
        Recuerdos::anotar(Recuerdos::MERIENDA);
        if (mensajes.actual && mensajes.actual->contexto == SOLO_HAMBRE)
          mensajes.ocultar(ahora, azarEntre);
      }
      Merienda::guardarAvisos();
    }
  }
  if ((!descanso.dormido() || (descanso.siesta && descanso.conLuz(ahora))) &&
      Vida::estado().etapa != Vida::HUEVO) {
    Suspension::prepararVigilia();
    int mg[3];
    if (Suspension::leerMg(mg)) {
      if (!descanso.dormido()) paseo.medir(ahora, mg[0], mg[1], mg[2]);
      // El parlante puede vibrar: mientras suena no se mide.
      if (!digitalRead(BITO_PA_CTRL) && quietud.medir(ahora, mg) && !siestaPedida) registrarContacto(ahora);
    }
    if (paseo.regresoNuevo) {
      Recuerdos::anotar(Recuerdos::PASEO);
      ajustarFelicidad(6);
      Vida::cuidado();
    }
  }
  if (AudioBito::consumirCancionCompleta()) {
    Recuerdos::anotar(Recuerdos::CANCION);
    cantoCompletoEn = ahora ? ahora : 1;
  }
  actualizarCrecimiento(ahora);
  atenderSerial(ahora);
  Suspension::atenderPrueba();
  atenderCargaCompleta(ahora);
  actualizarCinta(ahora);
  if (editor.abierto()) {
    animo.ultima = ahora;
    if (editor.redibujar) {
      presentarCuadro();
      editor.redibujar = false;
    }
    ponerLuz(editor.luz ? Brillo::PLENO : 0);
    delay(1);
    return;
  }
  if (!editando && !toqueAtendido) actualizarToque(ahora);
  if (descanso.dormido()) {
    if (!descanso.conLuz(ahora)) {
      ponerLuz(0);
      const int64_t sistema = sistemaMs();
      const int segundos = reloj.segundoDelDia(sistema);
      if (segundos < 0) return;
      const int fraccion = int((sistema - reloj.referenciaMs) % 1000);
      uint64_t espera = descanso.siesta ? Descanso::esperaSiestaUs(segundos, fraccion)
                                        : Descanso::esperaUs(segundos, fraccion);
      // Recién mandado a la siesta, un rato sin escuchar el movimiento.
      const uint64_t gracia = uint64_t(descanso.graciaMs(ahora)) * 1000;
      const bool conMovimiento = gracia < 100000;
      if (!conMovimiento && gracia < espera) espera = gracia;
      if (espera < 100000) {
        delay(1);
        return;
      }
      // Con el «-» apretado, esperar a que lo suelte: es el menú.
      if (pulsaMenos.antes) {
        delay(2);
        return;
      }
      refrescoCompleto = true;
      validarDespertar = Suspension::dormir(espera, BOTON_MAS, BOTON_MENOS,
                                            descanso.siesta ? INT_TOUCH : -1, conMovimiento);
    } else if (ahora - ultimoCuadro >= CUADRO_MS) {
      ultimoCuadro = ahora;
      const uint32_t dt = ahora - descanso.desde;
      poseVisible = poseDormida(dt);
      if (dt < 1400) poseVisible = mezclar(poseDesde, poseVisible, suave(dt / 1400.f));
      presentarCuadro();
      encenderLuz(ahora);
      ++cuadros;
    }
    return;
  }
  if (Vida::estado().etapa == Vida::HUEVO || nacimiento.presentando) {
    if (ahora - ultimoCuadro >= CUADRO_MS) {
      ultimoCuadro = ahora;
      if (nacimiento.presentando) {
        const float t = float(Vida::estado().edadEtapa());
        poseVisible = poseDe(CONTENTO);
        poseVisible.ojoAbierto = suave(t / 510.f) * suave(fabsf(t - 950.f) / 115.f);
        poseVisible.bodyDY = -5.f * sinf(suave(t / 900.f) * 3.14159f);
        poseVisible.canto = AudioBito::apertura();
      }
      presentarCuadro();
      encenderLuz(ahora);
      ++cuadros;
    }
    return;
  }
  actualizarFelicidad(ahora);
  if (reaccion == REACCION_NADA && !(celebraCargaHasta && ahora < celebraCargaHasta))
    sincronizarEmocion(ahora);
  if (celebraCargaHasta && ahora >= celebraCargaHasta) celebraCargaHasta = 0;
  actualizarAnimo(ahora);
  {
    const bool vigiliaNormal = !descanso.dormido() && !descanso.vigilia &&
                               Vida::estado().etapa != Vida::HUEVO && !nacimiento.presentando;
    if (vigiliaNormal && !compania.enVigilia)
      compania.entrarVigilia(Vida::estado().actividadMs, ahora, azarEntre);
    if (vigiliaNormal) compania.actualizar(Vida::estado().actividadMs);
    atenderCambioModo(ahora);
    atenderRegalo(ahora, vigiliaNormal);
    if (vigiliaNormal && !menu.abierto) atenderPedido(ahora);
    atenderPreguntar(ahora);
    if (vigiliaNormal) {
      atenderTormenta(ahora);
      atenderJuegosMenu(ahora);
      atenderHambre(ahora);
      atenderSiesta(ahora);
    }
    atenderOcupacion(ahora, vigiliaNormal);
    if (vigiliaNormal && bano.actualizar(ahora, segundosLocales, banoLibre(ahora), azarEntre))
      atenderBano(ahora);
    // Un contacto, una planta o un cartel lo terminan sin apuro.
    if (momento.activo() && (reaccion != REACCION_NADA || toqueAbajoAntes || !vigiliaNormal))
      momento.programar(ahora, azarEntre);
    if (vigiliaNormal &&
        momento.actualizar(ahora, Vida::estado().etapa == Vida::NINEZ && banoLibre(ahora), azarEntre)) {
      if (momento.tipo == Momentos::SORPRESA) AudioBito::cantar(CHIRP_CURIOUS);
      if (momento.tipo == Momentos::ENTUSIASMO) AudioBito::cantar(CHIRP_HAPPY);
    }
    const bool escenaLibre = BITO_JUEGOS && vigiliaNormal && !hambriento() && (!descanso.velada || juegoPedido) && !descanso.cabeceando && !saludoPendiente && !bano.activo() && !momento.activo() &&
        !enEscena() && !ocupacion.leyendo() &&
        (descanso.etapa != Descanso::SOMNOLENCIA || juegoPedido) && !Bateria::baja() &&
        reaccion == REACCION_NADA && !mensajes.actual && !animo.activo() &&
        !Merienda::escena().frutaVisible() &&
        Merienda::escena().fase != Merienda::INDICIO &&
        !crecimiento.activo && !(celebraCargaHasta && ahora < celebraCargaHasta) &&
        gesto == GESTO_NADA && !toqueAbajoAntes;
    if (juegoPendienteToque && reaccion == REACCION_NADA) {
      juegoPendienteToque = false;
      // Si está a un costado, primero vuelve al centro.
      if (escenaLibre && !juego.activo()) juego.proximo = ahora;
    }
    if (juego.activo()) {
      // El audio no lo corta: el trino con que empieza también es sonido.
      if (!escenaLibre && reaccion == REACCION_NADA) juego.cancelar(ahora, false);
      if ((descanso.etapa == Descanso::SOMNOLENCIA && !juegoPedido) || Bateria::baja() || descanso.dormido())
        juego.cancelar(ahora, true);
      juego.actualizar(ahora);
      if (!juego.activo()) {
        juegoPedido = false;
        programarJuego(ahora);
        proximaCuriosidad = ahora + esperaCuriosidad();
        proximoGesto = ahora + esperaGesto();
      }
    } else if (escenaLibre && !cancionPendiente && AudioBito::permiteAutomatico(ahora) &&
               plazoCumplido(ahora, juego.proximo)) {
      if (ocupacion.centrado()) empezarJuego(ahora);
      else ocupacion.irAlCentro();
    }
  }
  const uint32_t intervalo = ahora - ultimoCuadro;
  if (intervalo >= CUADRO_MS) {
    if (intervalo > intervaloMaximo) intervaloMaximo = intervalo;
    poseJuego = juego.pose(ahora);
    actualizarAnimacion(ahora);
    ultimoCuadro = ahora;
    if (!descanso.vigilia) {
      actualizarMensajesYCanto(ahora);
      inventar();
    }
    // Repetir con las hojas de este cuadro y con lo que haya cancelado un cartel.
    poseJuego = juego.pose(ahora);
    presentarCuadro();
    encenderLuz(ahora);
    ++cuadros;
  }
}
