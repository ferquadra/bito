# BITO 1.2.2 · suspensión y vigilia silenciosa

La placa con la primera revisión de 1.2.2 registró 14 agitaciones aceptadas, un descarte y cero errores en vigilia. Fer confirmó el despertar por movimiento desde suspensión: `ciclos=1 causa=7 vigilia=1 sonido=0 PA=0`. Al terminar la vigilia la luz se apagó sin transición visible.

Nueva revisión instalada y arranque verificado por USB, con INT1 detectada y cero errores. Del segundo 25 al 30 BITO cabecea, bosteza, baja las hojas, cierra los ojos y respira dormido. Un contacto cancela la secuencia y reinicia los 30 s. El amanecer tiene prioridad. Pasaron las pruebas de descanso y toque; falta observar la animación en placa.

## Implementación

- `bito_suspension.cpp/.h`: prueba del QMI8658 despierto, interrupción por movimiento en GPIO 10 y suspensión ligera. Usa el bus de Hall, ±8 g para medir los ejes y ±2 g en detección de movimiento. Tras reset espera 35 ms y comprueba datos válidos. Sin sensor quedan temporizador y botones; si falla la suspensión se conserva el bucle con luz apagada.
- `bito_movimiento.h`: umbrales iniciales de ensayo. El QMI avisa a partir de 140 mg; antes de iluminar se buscan dos inversiones de sentido de al menos 180 mg en un eje durante una ventana de hasta 640 ms. No son valores calibrados.
- `bito_audio.cpp/.h`: esperar la purga del audio y pausar el canal I2S antes de dormir. Reactivarlo al volver sin encender el amplificador.
- `BITO.ino` y `bito_descanso.h`: vigilia nocturna silenciosa de 30 s renovada por contacto, sin carteles ni cantos; si llega la mañana continúa despierto. Se vuelve a leer la hora y se envía un cuadro completo antes de encender la luz. El panel conserva su configuración, sin orden de reposo profundo al ST7789.
- El temporizador se ajusta a las 08:00 o al próximo control interno de voltaje, lo que llegue primero. Durante el descanso se mide GPIO 0 al entrar y cada 30 min, sin encender la pantalla por esa causa. Sin porcentajes, detección de cargador ni umbrales críticos.

## Verificación

Arduino CLI 1.6.1, Arduino-ESP32 4.0.0. Programa: 435.380 bytes (33 %). Variables globales: 20.668 bytes (6 %). SHA-256 de `build/BITO.ino.bin`: `c3e0f6383b547c29bc343e25e70999533dcbcaebbf67c124e9181aea4079c9be`.

En la primera agitación se registró `STATUS1=04` con GPIO 10 aún alto a los 2 ms. Esta compilación comprueba la liberación después de salir del modo de detección y antes de evaluar los ejes.

Pasaron `tests/movimiento.cpp`, `tests/descanso.cpp`, `tests/reloj.cpp`, `tests/toque.cpp`, `tests/mensajes.cpp` y `tests/canto.cpp`. Incluyen señales sintéticas, diez ciclos simulados, desbordamiento y transición de vigilia nocturna a día. No prueban consumo, polaridad física ni continuidad de los buses.

## Ensayo en la placa

1. Primero, sin configurar una hora nocturna, usar `!` a 115200 y comprobar `imu_int=1` o `2`. Enviar `m`: durante 30 s comparar mesa quieta, apoyo, vibración y dos o tres movimientos suaves de ida y vuelta. Registrar `STATUS1`, `liberada`, `agitaciones`, `descartes` y `errores`. Si falla, revisar la señal antes de continuar.
2. Ajustar 07:59, dejar en reposo y comprobar a las 08:00 la luz, el reloj, el táctil y un canto diurno. El USB nativo puede desconectarse al dormir: consultar `!` tras reconectar. `ciclos` debe aumentar. Sin ese dato, la pantalla oscura por sí sola no prueba suspensión.
3. A las 23:30, tras 45 s, verificar que un toque, una pulsación aislada o una vibración incidental no enciendan la luz. Mantener ambos botones 3 s para corregir. Repetir diez ciclos de agitación y regreso al sueño. Una caricia al segundo 25 debe prolongar la vigilia otros 30 s, siempre en silencio.
4. Probar la agitación justo antes de las 08:00. Verificar que no vuelva a dormir al vencer la ventana. Revisar imagen completa, I2S, falsos positivos y ausencia de reinicios. Comparar dos noches equivalentes, con y sin suspensión, midiendo consumo de la placa y deriva contra un reloj externo. No inferir autonomía del voltaje aislado.

## Recuperación

Se verificaron 33 archivos en `~/ESP32/BITO-1.2.1.zip`, SHA-256 `6255b3b1b4105ff459cb185dbe315849d7829686cb9073d9ccc4b5649d809ac5`. Para volver, extraer en una carpeta nueva, entrar en `BITO`, ejecutar `shasum -a 256 -c SHA256SUMS` y usar la carga de `ENTREGA-1.2.0.md` desde esa carpeta sin recompilar. Usar el proyecto actual para instalar la 1.2.2, previa autorización y comprobación del puerto.
