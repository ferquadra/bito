# BITO 1.11.0 · La nave y la estrellita

Dos juegos nuevos, pedidos por Fer, que aparecen solo desde el menú. Incluye todo lo de la 1.10.3. **Compila y enlaza con el core oficial 3.3.5. No está cargada en ningún dispositivo.**

## Nave (`bito_nave.h`)

- Tres naves, tres avioncitos de papel para cada una. BITO se achica y queda abajo.
- Un toque en el cielo tira un avión hacia ese punto, en línea recta. El choque se mide durante todo el vuelo contra la forma de la nave, que nunca frena: hay que tirar adelante.
- Si falla los tres, la luz lo levanta, lo sacude y queda enojado unos segundos.
- Termina con estrellas: 3 naves, tres; 2 naves, dos; 1 o ninguna, una. Un toque ahí empieza otra partida.
- «-» sale. Si nadie juega por 30 segundos, se va sola.
- La dificultad está en `AVION_V` y `NIVELES`.

## Estrellita (`bito_bengala.h`)

- BITO sostiene una varilla de chispas que arde 40 segundos y le ilumina la cara. Un toque le saca más chispas.
- La luz recalcula toda la pantalla en cada cuadro. Falta ver en la placa que se mueva fluida.

## Menú

- Preguntar, Regalo, **Nave**, Cantar, Planta | Libro, **Estrellita**, Tormenta, Jugar, Siesta | Baño.
- Con 100 % de hambre o poca batería, estos dos tampoco se pueden elegir, como los demás juegos.

No guardan nada: no cambian claves, ficha de vida, contadores ni particiones.

Pasaron los treinta y un ejecutables locales, en uso normal y en ensayo.
