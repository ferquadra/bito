# BITO 1.3.2 · Crecer sin perder la identidad

Ensayo cargado en la placa. Fer confirmó el crecimiento de niñez a juventud y el dorado de las hojas al pasar a vejez, conservando color, personalidad e identidad. También confirmó la canción y los gestos más pausados. Aplazó el aniversario de noche y la continuidad tras reinicio. Respaldo `~/ESP32/BITO-1.3.2.zip`, 64 archivos, sin NVS. El anterior es `~/ESP32/BITO-1.3.1.zip`.

## Ciclo

`bito_incubacion.h` fija plazos de 64 bits. Desde la creación: huevo durante 3 h, niñez los 7 días siguientes, juventud durante otros 365 días, vejez indefinida. En ensayo: nacimiento a los 3 minutos, juventud a los 10 y vejez a los 20. Son tiempos acumulados desde la creación, no desde la carga ni desde la confirmación del reloj.

`bito_identidad.h/.cpp` lee la ficha v1 de 48 bytes y guarda en v2 sin volver a sortear el individuo. La antigua vista juvenil de 1.3.0 cuenta como juvenil desde su creación. La niñez de 1.3.1 mantiene su fecha de nacimiento. Si se cruzaron varios umbrales se presenta solo el último cambio. Una marca persistente conserva la transformación pendiente hasta completar su animación. Los binarios antiguos no interpretan v2; volver a cargar el ZIP anterior no restaura una partida.

`bito_crecimiento.h` y `BITO.ino` separan edad y presentación. La transformación dura 3,2 s. Se espera a salir del editor y del descanso, incluido el despertar transitorio por agitación. El niño se balancea con un traspié, conserva ojos grandes y solo la batería baja puede entristecerlo en uso normal. La escala del dibujo y el toque se ajustan juntos sobre el suelo. En la vejez las hojas se vuelven doradas y los gestos se espacian. Sin cambio de identidad, registro vocal ni semillas musicales. Los tres temas de 1.3.3 siguen pendientes.

`bito_mensajes.h` distingue contexto y vocabulario: primeras palabras, frases cortas tras el primer tercio de la niñez, repertorio juvenil y frases adicionales en la vejez. Se conservan los avisos de batería y sueño.

## Verificación

Pasaron los once ejecutables locales y cinco repeticiones rápidas (ánimo, incubación, identidad, crecimiento y mensajes). Se verificaron los límites un segundo antes, al cruzarlos y un segundo después, suspensión y reanudación, edad avanzada sin reinicio, migración, animación pendiente y textos con la fuente real.

- Normal `build`: 460.626 bytes. SHA-256 `33f091de664e46469d17aab5ba1d1f2bce7b5d509fe99c6cc69e5a9a2ffcf5ac`.
- Ensayo `build/ensayo`: 460.730 bytes. SHA-256 `a6fe3d579aae8d5c60d58062e631da319ff65af1bfdf14be17fc35397f8fc765`.

Ambos usan 22.108 bytes globales. Compilar primero el normal y luego el ensayo con `--build-property compiler.cpp.extra_flags=-DBITO_PRUEBA_INCUBACION`; el directorio normal contiene al de ensayo.

## Verificación y prueba física

1. El ensayo 1.3.2 conservó la vida de 1.3.1 `23c1a051c26422be` (menta, juguetón, registro 104, aire 6), cuatro cuidados al migrar y la hora diurna. `rapido=1`, `crecer_ms=600000`, `vejez_ms=1200000`.
2. Juventud: a los 600.086 ms, `etapa=2`, `escala=75`, `creciendo=1`, `transformacion_pendiente=1`. La escala subió 75 → 77 → 80 → 85 → 90 → 94 → 98 → 100. A los 603.328 ms, `escala=100`, `creciendo=0`, `transformacion_pendiente=0`, `rev=12`. Fer confirmó el agrandamiento.
3. Vejez: a los 1.200.118 ms, `etapa=3`, `rev=13`, `oro=0`, `creciendo=1`, `transformacion_pendiente=1`. El dorado subió 0 → 10 → 30 → 55 → 77 → 95 → 100. A los 1.203.271 ms, `oro=100`, `creciendo=0`, `transformacion_pendiente=0`, `rev=14`. Fer confirmó las hojas doradas. En ese tramo los cuidados pasaron de 4 a 10. Consulta posterior: `etapa=3`, `escala=100`, `oro=100`, `cuidados=10`, `ajuste=0`, `sonido=1`, misma identidad.
4. Voz en vejez: con `felicidad=70`, `ajuste=0` y `sonido=1`, `g` terminó en «Fin cancion» a los 15,5 s, `PA=0` después. Fer confirmó la canción y los gestos más pausados.
5. Fer aplazó el aniversario de noche y la continuidad tras reinicio. La 1.3.2 normal (7 días y 365 días) no se cargó. No forzar descarga.
