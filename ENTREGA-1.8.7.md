# BITO 1.8.7 · Paseos y lectura

Fer notó que casi siempre se lo encuentra quieto en el centro. En la 1.8.6 simulada pasaba así el 52 % del día, sin contar la planta. **No está compilada para la placa ni cargada.**

## Paseo y cositas

`bito_ocupacion.h`. Todo cede ante juegos, planta, baño, tormenta, carteles de sueño y contactos.

- Camina con pasitos a uno de cinco lugares y se queda ahí. A veces llega al borde y espía hacia afuera.
- Entre paseos se hamaca, marca el compás con un pie, mira alrededor o se estira. Pausas de 3 a 11 s.
- El alcance es de 52 px a cada lado en la niñez y de 32 px de grande.
- Antes de un juego vuelve al centro. Con la planta no camina, pero se entretiene y la mira.
- Las caricias, el globo del cartel y las salpicaduras lo siguen adonde esté.

## Libro

- Lee 15 min (`BITO_LIBRO_MS`) donde esté parado. Pasa páginas y cada tanto se asombra, se ríe, bosteza o te mira por encima.
- Primero entre 12 y 30 min después de despertar, los siguientes entre 50 y 80 min después de guardar el anterior.
- Un toque lo guarda, sin contar como mimo. Si termina solo, dice «¡Qué lindo cuento!».
- Mientras lee sigue cantando. No hay juegos, planta, tormenta ni carteles al azar. El baño le hace guardar el libro.
- Cinco colores de tapa, sin repetir el anterior.

## Serie

- `=` pasea. `$` abre un libro, o lo guarda si está leyendo.
- `!` agrega `lugar`, `accion`, `libro`, `libros` y `libro_s`.

## Pruebas

- Pasaron los veintiséis ejecutables locales, en uso normal y en ensayo.
- 10 días simulados, de 8 a 20: quieto el 18 % del tiempo, 8 s seguidos en promedio y 19 s como máximo. Lee el 18 % y pasea o se entretiene el 26 %. Unos 10 libros por día.
- Las canciones no bajan. Los juegos pasan de unos 78 a 62 por día, porque no juega mientras lee.
- Caricia reconocida en el centro y en los dos extremos.
- En la PC, dibujar el libro cuesta 1,8 veces lo que BITO en reposo.

Pendiente en la placa: compilar, cargar, medir cuadros por segundo caminando y leyendo, y comparar la batería. No cambian ficha de vida, claves NVS ni particiones.
