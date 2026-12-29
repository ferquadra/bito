# BITO 1.8.1 · Juegos redibujados y correcciones

Fer pidió corregir las fallas de los juegos de la 1.8, mejorar su dibujo y duplicar su duración. **No está cargada.** Falta una compilación correcta para la placa.

## Juegos

| Juego | 1.8 prevista | 1.8 real | 1.8.1 |
| --- | --- | --- | --- |
| Mariposa | 12 s | 10 s | 24 s |
| Pelota | 10 s | 8 s | 20 s |
| Burbujas | 14 s | 12 s | 28 s |
| Avioncito | 12 s | 10 s | 24 s |

- `bito_objetos.h`, nuevo: dibuja los juguetes con curvas, giro y bordes suavizados. El relleno usa enteros porque el C6 no tiene FPU.
- `bito_juegos.h`: trayectorias continuas en píxeles de pantalla. Los objetos entran y salen por los bordes; las burbujas nacen en la boca y se rompen en gotas.
- El avioncito vuela por detrás de BITO y no cruza la cara. Si la cinta de carga está visible, los objetos pasan por debajo de ella.
- BITO levanta un solo brazo para la pelota y el avioncito.

Las duraciones están en `bito_config.h`, pero las coreografías usan esos tiempos: cambiar una exige ajustar sus claves.

## Correcciones

1. Los juegos terminaban 2 s antes de lo previsto.
2. Mariposa, pelota y avioncito daban saltos de 50 a 100 px. La mariposa podía desaparecer al posarse.
3. Un juego cancelado por un cartel o la planta quedaba trabado hasta que se iban.
4. Un roce fallido cortaba el juego y podía empezar otro enseguida. Ahora se sortea un plazo nuevo, también al cambiar de modo y al despertar.
5. El cambio de modo ahora ajusta las esperas reales de canto y cartel.
6. Un mimo antes de dormir ya no deja el modo social para la mañana siguiente.

Los gestos espontáneos, carteles y cantos automáticos esperan a que termine el juego. La planta, el toque, la noche y la batería baja lo siguen cortando.

## Pruebas

- La primera compilación para la placa falló: los prototipos automáticos de Arduino usaban `Lienzo` antes de declararla. Se agregó la declaración anticipada. Falta repetir la compilación con `arduino-cli`.
- Pasaron los veinte ejecutables locales, en uso normal y en ensayo. `tests/jornada.cpp` fallaba en ensayo por un error del propio test.
- El sketch completo compiló en la PC con el hardware simulado. Seis horas de `loop()` simuladas: todos los juegos terminaron enteros.
- Lienzo completo y franjas dan la misma imagen en los cuatro juegos, en niñez y juventud.

Pendiente: compilar con `arduino-cli`, medir `max_ms` con `!` durante un juego y mirarlo en la pantalla real. No cambiaron la ficha de vida, NVS ni las particiones.
