# BITO 1.9.0 · Menú de eventos y más regalos

Fer pidió un menú para desencadenar eventos con los botones, cuatro regalos más y una sombra para que se distingan de la panza clara. **No está compilada para la placa ni cargada.**

## Menú (`bito_menu.h`)

- «-» lo abre y lo cierra. «+» pasa a la siguiente opción y al final vuelve a la primera. Un toque en cualquier lugar elige la marcada.
- Regalo, Cantar, Tormenta, Planta y Libro. Letra de 33 px, un dibujo por opción y una línea entre una y otra. La elegida va en una franja oscura.
- Se cierra solo a los 20 s sin uso. Con el menú abierto, «+» no hace caer regalos.
- «+» y «-» juntos durante 3 s siguen abriendo el ajuste de hora.
- En la siesta, «-» lo despierta y abre el menú. De noche y en el huevo no se abre.
- Entran cinco opciones por pantalla. Con más, la lista se corre y aparece una marca al costado.
- Para sumar una: una línea en `OPCIONES`, un dibujo en `icono()` y un caso en `atenderPedido()`.

## Qué hace cada opción

- **Regalo:** lo mismo que «+».
- **Cantar:** inventa y canta una melodía nueva. Si está con la planta, canta al lado.
- **Tormenta:** empieza la escena completa.
- **Planta:** crece en 25 s en vez de 3 min, tenga hambre o no. La fruta se da con un toque, como siempre.
- **Libro:** lee 15 min, también después de las 21:30.
- Lo que esté haciendo se corta: guarda el libro, termina el juego, se va la planta o se disuelve la tormenta en 2 s. El regalo no corta la tormenta. Si está en el baño, el pedido espera a que vuelva.
- Con poca batería, no canta, no lee ni empieza la tormenta, y avisa que necesita recargarse.
- Las apariciones naturales siguen con sus tiempos.

## Regalos

- Cuatro nuevos: astronauta, caramelo, nave extraterrestre y cohete. Son diez.
- Sombra difusa con la forma de cada uno (`Silueta`). Se calcula una vez por regalo y usa unos 3,6 KB de memoria.

## Letra

- `bito_fuente_menu.h` sale de `tools/generar_fuente.py`. Suma unos 10 KB de flash. `bito_fuente.h` no cambió.

## Serie

- `-` y `+` hacen lo mismo que los botones. `>` elige, como un toque.

## Pruebas

- Pasaron los veintinueve ejecutables locales, en uso normal y en ensayo.
- Con el `loop()` real: cada opción desde quieto, leyendo, jugando, con planta y en la tormenta, sin errores de memoria.

Pendiente en la placa: compilar, cargar y probar los botones. No cambian ficha de vida, claves NVS ni particiones.
