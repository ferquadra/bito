# BITO 1.7 · Paseos, recuerdos y uso diario

Fer pidió terminar 1.6 y 1.7 sin las pruebas intermedias y dejar el aparato para la prueba definitiva. Se cargó la versión normal, con tiempos reales. Respaldo de la 1.5: `~/ESP32/BITO-1.5.zip`, 111 archivos, sin NVS. Hall y el volcado de fábrica siguen intactos.

## 1.6 · Paseos

En vigilia el acelerómetro mide cada 40 ms. Un movimiento sostenido de 8 s abre el paseo. Si dura al menos 12 s y después hay 2,5 s de quietud, BITO vuelve contento: sonríe, levanta los brazos y, si hay sonido, da un trino. Una sacudida breve no alcanza. No hay distancia, rumbo ni números en pantalla.

Los umbrales quedan provisionales: no se midieron caminata, escritorio, mochila ni sacudida en esta entrega.

## 1.7 · Recuerdos

Cada individuo guarda en la clave `r` su primera canción completa, sus paseos y sus meriendas. Solo menciona un recuerdo ya anotado: «Fuimos de paseo», «Canté una canción», «Qué rica frutilla». Un huevo nuevo empieza sin recuerdos.

## Uso cargado

`BITO 1.7`, `rapido=0`. Recuperó la vida de producción `d229ea12c09f4166`, juventud, por NVS. La vida del ensayo, `23c1a051c26422be`, sigue en el espacio de ensayo y no se mezcló. Tras la carga pide la hora. `merienda`, paseos y recuerdos arrancan en cero para este individuo de uso diario.

## Compilaciones

Pasaron los quince ejecutables locales.

- Normal `build`: 474.498 bytes de sketch, archivo 474.752. SHA-256 `8c8d45f953362e92c8a6df9dc0478bfbbe04c16d83a95487d16e46b7cbf6dbf2`. Globales: 23.172 bytes.
- Ensayo `build/ensayo`: 474.688 bytes de sketch, archivo 474.944. SHA-256 `8692767dae77ae12c0f9e017a54bcf473b38aafd3e969d5ffc8a285c6fd22835`.

## Planta con manzana

Cuando BITO tiene hambre aparece una maceta. Crece un tallo recto y después otros inclinados al azar. Al final sale una manzana. Un toque breve la da de comer y la planta desaparece hasta la próxima oferta.

En la prueba, Fer no vio la planta. Por serie sí creció: fase 2 y 3, `fruta=1`. Mientras se confirma la hora la escena no se muestra, y la oferta podía terminar en esa espera. Ahora la merienda queda en pausa con el reloj abierto y, al confirmar, puede empezar enseguida. La maceta y los tallos quedaron más grandes. Fer autorizó la carga. En placa: misma vida, `hambre_ms=6420447`, `comidas=0`, reloj pendiente.

## Merienda en la prueba de Fer

A las 16:26, con USB, BITO sí tenía hambre: `hambre_ms=4421985`, `comidas=0`, fase en calma entre ofertas. Fer vio la fruta y la tocó sin poder alimentarlo. El dibujo estaba en x=206, fuera del tramo táctil calibrado hasta x≈161. La corrección acerca la fruta, agranda la zona y acepta un toque breve, sin arrastrar. Compilada, todavía no cargada.

- Normal corregido: 474.606 bytes de sketch. SHA-256 `2076fa13178f2f08b8b18b5a4651f946fcebc4e891bbeaee78ef172f688e83a9`.
- Ensayo corregido: 474.798 bytes de sketch. SHA-256 `33bd1ec7f51cd81828b7962fbda4037de6fbdaef30d3237dcd06db7151a948b8`.

## Huevo, planta y aviso

Sin diez toques, el huevo nace a las 3 horas. Cada toque sobre el huevo lo mueve y suma un cuidado. Con 10 toques el nacimiento baja a 10 minutos. Las rajaduras avanzan con el tiempo del plazo vigente. Al nacer antes, la edad de la ficha salta al origen de la niñez para no romper las etapas siguientes. La vida actual de juventud no cambia.

La planta, una vez crecida, espera 30 minutos si nadie toca la manzana. Al aparecer la maceta suenan tres notas de grave a aguda.

Fer autorizó la carga. En placa: `BITO 1.7`, `rapido=0`, misma vida `d229ea12c09f4166`, juventud, `comidas=2`, reloj pendiente. Pasaron los quince ejecutables locales, en uso normal y en ensayo.

- Normal `build`: 476.250 bytes de sketch, archivo 476.496. SHA-256 `a1801499e615b04d76a7c69ce6f78f2c95ee137ec494cb2c5f4030b01ca4db82`. Globales: 23.196 bytes.
- Ensayo `build/ensayo`: 476.466 bytes de sketch, archivo 476.720. SHA-256 `28d22927fcae83c7256b4d67cf2a8a7fcca0e8282d1fc66d695e221531abb4ae`. En ensayo el huevo nace a los 3 min, o a los 30 s con 10 toques, y la planta espera 30 s.

## Indicador de carga

Esquema oficial Rev1.1: ETA6098 con pin STAT, `CHG_STAT` en el pad de expansión, LED de carga en la placa, divisor de batería en GPIO 0. Ningún GPIO lee STAT ni VBUS. GPIO 12/13 son USB. No se tocó el hardware.

El uso diario es un cargador de enchufe a USB-C. Ese cargador no enumera USB. Fer eligió no abrir la carcasa ni puentear `CHG_STAT`.

Estados estimados: `CARGANDO` si la tensión filtrada sube de forma sostenida; el USB de la Mac solo suma evidencia. `LLENA` si, tras esa sesión, la tensión queda alta y estable. 4,20 V no alcanza. `DESCONECTADA` si la tensión baja. El canto y el cambio de luz reinician la referencia. Si se enchufa con la batería ya cerca de 4,20 V y quieta, la cinta puede no aparecer.

La cinta y el rayito están compilados. Si el cartel no entra a la derecha de la cinta, se oculta la cinta mientras dura el mensaje. «¡Ya tengo energía!» mide 171 px y usa el ancho completo. La celebración no cambia la felicidad y no corre de noche ni en el huevo, salvo un balanceo.

Simulación `r/s/t/u/w` solo con `BITO_DEBUG=true`. En uso diario queda apagada. `!` informa `carga`, mV, USB y sesión.

Fer autorizó la carga. En placa: `BITO 1.7`, `rapido=0`, vida `cc122ccf63ce64ea`, niñez, `comidas=4`, `paseos=14`. Tras confirmar la hora quedó de noche. `!` informó `usb=1` y `carga=0 sesion=0`: la cinta no podía sostenerse, porque `HWCDC::isConnected()` solo es verdadero mientras el monitor serie está abierto.

La estimación de pared pide unos 22 mV de subida en 20 s y no toma como carga el rebote posterior al canto o al apagar la luz. Fer autorizó la carga. En placa: `BITO 1.7`, `rapido=0`, vida `cc122ccf63ce64ea`, niñez, reloj pendiente. Con la Mac, `usb=1 sesion=1 carga=2`: arranque alto, cinta llena sin celebrar. La prueba con cargador de pared sigue pendiente. Pasaron dieciséis ejecutables locales.

- Normal `build`: 480.540 bytes de sketch, archivo 480.800. SHA-256 `f2e4a9faa7cf753257833249a1427ebdc0dff5841d00b122037d67e1cfacd9f3`. Globales: 23.268 bytes.
- Ensayo `build/ensayo`: 480.756 bytes de sketch, archivo 481.008. SHA-256 `f1223056c41b0245df613f0d9941e8b7056820956ee01bed2bc909743b09004c`.

## Continuidad tras el apagado

Fer pidió conservar a BITO si se apaga del todo o se agota la batería, y dejar el huevo nuevo solo para un comando con la Mac. Un encendido sin RAM retenida recupera la última ficha válida de NVS. El tiempo apagado no suma edad. La hora se pierde y se pide de nuevo. La ficha sigue guardándose cada 15 minutos, al cambiar de etapa y antes de `~R~`. Un corte brusco puede perder hasta ese tramo.

Por USB a 115200, `~N~` crea otro individuo, siembra NVS y reinicia. Recuerdos, merienda y partituras del identificador anterior no se heredan. `~R~` sigue reiniciando al mismo.

Fer pidió copiar la vida y cargar. Respaldo en `~/ESP32/BITO-vida-20261229/`: `nvs.bin` SHA-256 `3cf8b2c81492215421bb091b11a60c21c38126ed61bfe8f0d6868890e6374dc2`, ficha, serie y `vida.json`. Antes de cargar: `vida=cc122ccf63ce64ea`, `rev=106`, `cuidados=305`, `comidas=13`, `paseos=34`. Tras cargar y un `~R~` para recuperar el táctil: misma vida, `rev=107`, `touch=1`, reloj pendiente.

Pasaron los ejecutables locales, en uso normal y en ensayo.

- Normal `build`: 481.328 bytes de sketch, archivo 481.584. SHA-256 `528c1be34dea862dbafcaeb4a5ffa25c3feb9e66f0b5098103e24d716cc04321`. Globales: 23.268 bytes.
- Ensayo `build/ensayo`: 481.544 bytes de sketch, archivo 481.792. SHA-256 `01ab729028e9a235294d1dfd9d8fab16862b09011ac62bae45899cba6005b50f`.
