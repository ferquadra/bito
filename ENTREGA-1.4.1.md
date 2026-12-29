# BITO 1.4.1 · Ocho interpretaciones por tema

Compilaciones verificadas, sin carga. En placa sigue el ensayo 1.4.0. Fer confirmó que los tres temas se distinguen. Respaldo `~/ESP32/BITO-1.4.0.zip`, 69 archivos comprobados, sin NVS.

## Qué cambia

Las partituras base siguen en el generador 2 y en la clave NVS `p`. Cada tema admite ocho interpretaciones calculadas al cantar, sin guardar 24 partituras:

1. Base
2. Eco breve y más suave de la respuesta
3. Dos notas de adorno antes del cierre
4. Acento desplazado, con la pausa compensada y un poco más de deslizamiento
5. Nota central sostenida y remate más corto
6. Respuesta en otro registro, dentro de 0 a 7
7. Trino corto y un silencio
8. Cadencia alternativa que vuelve al centro, con tempo entre −8 % y +8 %

El primer compás no cambia. No se acumulan todos los efectos a la vez. Si al limitar el registro una variante coincide con la base, se prueba otro giro. En 64 individuos las 24 interpretaciones quedaron distintas y el inicio se conservó.

`h`, `i` y `j` siguen pidiendo la base. `k` a `q` piden las variantes 2 a 8 del tema 1. El canto espontáneo sigue en la variante base. El sorteo de variantes, el tempo de vejez y la prueba de oído quedan para 1.4.2 y 1.4.3.

## Compilaciones

Pasaron los doce ejecutables locales. Globales: 23.028 bytes.

- Normal `build`: 467.722 bytes de sketch, archivo 467.968. SHA-256 `81543c06c8087b585d3a5ccba862edb4b434c9be9b35f4bb0bbd32ea54e9e8fe`.
- Ensayo `build/ensayo`: 467.860 bytes de sketch, archivo 468.112. SHA-256 `4ea6bba33fe9e28b5aee8625e691d2f81f62b22dff045b551f16c44fce467902`.

## Prueba física pendiente

1. Cargar el ensayo sin PWR. Si pide hora, confirmarla. Comprobar la misma vida y `BITO 1.4.1`.
2. Escuchar `h` y después `k`, `l` y `q`. El comienzo debe reconocerse; el resto, cambiar.
3. No avanzar a 1.4.2 sin esa devolución.
