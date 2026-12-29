# BITO 1.2.3 · calibración de batería

Compilada para la ESP32-C6, sin cargar. La placa conserva la 1.2.2 con regreso animado al sueño. El bloqueo crítico persistente está desactivado (`BITO_ENSAYO_BLOQUEO=false`). Esta compilación no garantiza protección frente a la descarga.

## Qué se puede medir

El [esquema de Waveshare](https://github.com/waveshareteam/ESP32-C6-Touch-LCD-1.54/blob/main/Hardware/schematics/ESP32-C6-Touch-LCD-1.54.pdf) identifica el cargador ETA6098, STAT en la red CHG_STAT y un divisor de 200 kΩ y 100 kΩ hacia BAT_ADC en GPIO 0. No figura un GPIO para CHG_STAT o VBUS. Falta contrastar la revisión física. La sesión USB no identifica un cargador de pared.

`bito_energia.cpp` reutiliza la fórmula de Hall: ocho lecturas en mV con atenuación de 11 dB, promedio por tres. Guarda 144 muestras circulares en RAM, sin escribir por cuadro: cada 5 s en vigilia, cada segundo con el amplificador activo y al cambiar luz o audio. El historial no sobrevive a un reinicio. `bito_suspension.cpp` programa el siguiente control durante el descanso a 15 min o 1 min con tensión baja, sin retrasar el despertar de las 08:00.

`bito_energia.h` filtra la tensión y excluye lecturas durante el canto de las decisiones. `BITO.ino` baja los brazos y favorece bostezos con poca energía. `bito_mensajes.h` ofrece «Necesito recargarme» en un turno normal. No hay indicadores ni porcentajes. Umbrales experimentales en `bito_config.h`: baja a 3550 mV, normal a 3700, crítica a 3350 y recuperación a 3800. No son valores calibrados.

Solo en ensayo de banco, el estado crítico se guarda en NVS al cambiar de estado. Antes del reloj, la pantalla o los gestos, se apagan luz y amplificador y solo se habilita el temporizador de sondeo. La recuperación experimental exige cinco muestras altas consecutivas con subida adicional de 120 mV tras dos sondeos de reposo. Puede confundir un rebote lento con carga o no salir si arranca ya cargado. No habilitar en entrega sin una evidencia de recarga validada. No provocar descargas completas.

## Prueba física sin agotar la batería

1. Al cargar, dejar la configuración horaria sin confirmar unos 40 s. Consultar `!` y `v` por USB a 115200. Comparar luz encendida y apagada. `v` devuelve segundos desde arranque, mV, luz y amplificador.
2. Ajustar una hora diurna. Medir 30 s en reposo, pedir `g`, esperar la canción y otros 30 s. Anotar las horas de cada cambio.
3. Sin apagar ni pulsar PWR, desconectar el cable de datos y observar 60 s con batería sola. Conectar a un cargador de pared 90 s, desconectar 60 s y volver a la Mac. Consultar `v` antes de que se sobrescriban las muestras. Repetir con distinta carga natural. Comprobar que no hubo reinicio.
4. Comparar caída por canto, rebote, nivel estabilizado con cargador y al desconectar. Medir el costo de sondeos nocturnos. No dar por confirmados el bloqueo, la recuperación, la continuidad al reiniciar ni el ahorro sin pruebas físicas. Si la evidencia es ambigua, mantener solo la advertencia.

## Verificación y recuperación

Pasaron `tests/energia.cpp`, `tests/mensajes.cpp`, `tests/reloj.cpp`, `tests/toque.cpp`, `tests/descanso.cpp`, `tests/movimiento.cpp` y `tests/canto.cpp`. Las pruebas de energía simulan caídas por audio, histéresis, restauración de la marca, rebote, conexión breve y recuperación diurna/nocturna. No ejercitan NVS ni el circuito real.

Arduino CLI 1.6.1 y Arduino-ESP32 4.0.0: 437.798 bytes de programa (33 %) y 21.868 bytes de variables globales (6 %). SHA-256 de `build/BITO.ino.bin`: `76f7c12f5d4dca862b2c7b611166290a21ede1e031cce3d1389b6aa88ca38af0`.

Respaldo previo `~/ESP32/BITO-1.2.2.zip`: 38 archivos verificados, SHA-256 `4c0b9fde16dd93ff5d68c9d7534c6defc9ba49b5bb6654644b7d84b587f0d9ad`. Para restaurar, extraer en una carpeta nueva y ejecutar `shasum -a 256 -c SHA256SUMS` desde la subcarpeta `BITO`. Usar los comandos de carga de `ENTREGA-1.2.0.md` desde esa carpeta sin recompilar. Para instalar 1.2.3 usar el proyecto actual con la placa despierta y el monitor cerrado.
