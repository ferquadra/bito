# BITO 1.8.3 · Plantas nuevas, trinos y más variaciones

Fer pidió que se distingan las variaciones de las canciones en la niñez, un trino al aparecer un juego o la planta, y plantas grandes y distintas que crezcan en 3 minutos. **No está compilada para la placa ni cargada.**

## Plantas

- Cinco: manzano, frutillas, banano, parra y cactus con tuna. Cada una con su maceta y su fruta. Nunca sale la misma dos veces seguidas.
- Crecen en 3 min, antes 8 s: maceta, tallo, hojas, flores y fruta. La espera con la fruta lista sigue en 10 min y las reofertas en 30–60 min.
- BITO se corre 24 px a la izquierda (28 de grande) mientras hay planta. Las zonas de mimos lo siguen. Mira la planta al aparecer y cada 9 s.
- La zona de toque de la fruta va de x=148 al borde derecho, porque ahí la calibración del táctil es imprecisa.
- `bito_plantas.h` guarda la planta dibujada (unos 24 KB de heap) y renueva una tira por cuadro. Sin esa memoria la dibuja directo, más lento.
- «Qué rica frutilla» pasa a «¡Qué rica fruta!».

Mientras hay planta no hay juegos, igual que antes: ahora son hasta 13 min por aparición.

## Sonido

- Trino al empezar cada juego, también si sale por un toque.
- Trino propio, corto y ascendente, cada vez que aparece la planta y en cualquier modo. Si algo está sonando, la planta espera.
- En la niñez las canciones se recortan a 4 frases antes de aplicar la variante. Las 24 interpretaciones se distinguen; antes eran 16.

## Pruebas

- Pasaron los veinte ejecutables locales, en uso normal y en ensayo.
- Con el `loop()` real y el táctil simulado, en los dos tamaños: crecimiento en 180 s, mimo con BITO corrido y comida con un toque, en las cinco plantas.
- Lienzo completo y franjas dan la misma imagen. Sin errores de memoria en esa simulación con AddressSanitizer.

## Para verificar en la placa

- Compilar con `arduino-cli` y cargar.
- Que la fruta responda al toque: está a la derecha del tramo calibrado.
- `max_ms`, `heap` y `min` con `!`, con una planta visible.

No cambian ficha de vida, claves NVS ni particiones.
