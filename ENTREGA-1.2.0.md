# BITO 1.2.0 · reloj y silencio nocturno

Carga autorizada y verificada el 28/12/2026. El plan vigente es `BITO-Plan-1.2-a-1.7.md`. No se activaron sueño, ahorro, IMU, batería, edad ni actividad acumulada.

## Respaldo anterior a las ediciones

`~/ESP32/BITO-1.1-con-cancion.zip` · SHA-256 `7dbc59f17816c96cf145f4a24eb5526b3588af9c81dfcb86938bcebebdabb78a`. Comprobados el ZIP, las 28 sumas tras descomprimir, las 48 notas de `CANCION`, el comando `g` y la presencia de la aplicación en la imagen combinada. El ZIP sin sufijo no contiene la canción.

La consulta `!` en la 1.1 registró 38.865.230 ms desde el arranque (10 h 47 min), 89 carteles y 155 cantos autónomos. En 10,148 s hubo 233 cuadros (23,0 FPS), 191.992 bytes libres y 191.828 de mínimo. Fer informó más de 10 h de funcionamiento y más de 9 h con batería según el plan. No es una medición de autonomía total.

## Cambios

- `bito_reloj.h`: hora local con referencia de 64 bits, clasificación por minuto y editor independiente del hardware. `BITO.ino` lee `gettimeofday()` y retiene la referencia en memoria RTC. Ajustar HH:MM fija el segundo local en cero sin modificar el reloj del sistema. No se escribe la hora en flash. Un arranque en frío, un reinicio sin referencia retenida o una lectura inválida piden hora. En el núcleo C6 instalado figura `CONFIG_LIBC_TIME_SYSCALL_USE_RTC_HRT=1` con RC interno. La continuidad real en suspensión no está comprobada.
- `BITO.ino`: botones activos en bajo con antirrebote de 30 ms. Dígitos de 60 px, ancho máximo de 196 px para `88:88`, sobre el mismo lienzo. El editor consume los contactos y las sueltas. Los gestos y plazos mantienen `millis()`; al salir se programan nuevas esperas. No usar la hora corregible para medir edad ni actividad futura.
- `bito_audio.h/.cpp`: bloqueo común a todos los pedidos, cancelación de pendientes, GPIO 15 bajo y purga silenciosa del DMA. Se conserva la respuesta normal al tocar durante la canción de día.
- `tests/reloj.cpp` y `AGENTS.md`: simulación y guía actualizada. Modos rápidos y de diagnóstico apagados.

## Verificación local

Arduino CLI 1.6.1, Arduino-ESP32 4.0.0. Compilación correcta: 400.844 bytes de programa (30 %), 19.808 de variables globales (6 %). La RAM libre real y los FPS de la 1.2.0 requieren carga. SHA-256 de `build/BITO.ino.bin`: `8b302c172391d92dc1740986f93c303ee54fea4a79e5068e30414d52ffdf527d`.

Pasaron `tests/reloj.cpp` (400 días simulados, ocho vueltas del contador, correcciones, contactos, botones y límites de audio), `tests/toque.cpp`, `tests/mensajes.cpp` y `tests/canto.cpp`. La simulación comprueba la autorización de audio, no el parlante ni el DMA físico.

## Prueba en placa

Al arrancar, USB informó `touch=1 audio=1 rapido=0`, edición de horas sin hora válida y 191.896 bytes libres. Antes y después de enviar `g` se registró `sonido=0 PA=0`. Falta medir FPS en la escena tras confirmar la hora.

1. Encender sin Mac y sin mantener BOOT/−. Debe aparecer 12:00 sin sonidos. Esperar 30 s: luz apagada. Un toque vuelve a encenderla sin cambiar de campo. Verificar contraste, ceros iniciales y centrado.
2. Probar ambas vueltas 00 ↔ 23 y 00 ↔ 59. Mantener + o −: primera repetición a los 450 ms, luego cada 120 ms y tras 2 s cada 70 ms. Fijar 23:30. Mantener el primer contacto 5 s: solo al soltar debe pasar a minutos. El segundo toque y suelta devuelve a BITO sin gesto de atención. Sigue visible y en silencio.
3. Mantener ambos botones 3 s y soltarlos. Cambiar un campo, esperar 30 s sin entrada y reabrir: debe seguir la hora anterior, sin aplicar la edición. Probar correcciones en ambos sentidos.
4. Con USB a 115200 probar `g` sin hora, en edición y de noche: no debe sonar. Fijar 21:59 y enviar `g` unos 50 s después. Comprobar corte a las 22:00 sin chasquido ni boca cantando. Repetir con un gesto pendiente. Probar caricias, cosquillas y carteles.
5. Comprobar 23:59 → 00:00 y 07:59 → 08:00. No debe haber ráfaga al amanecer. Probar `g` de día y su interrupción por caricia. Enviar `!` dos veces en la escena: `segundos_dia` indica hora local, `sonido` permiso, `PA` amplificador y `audio` disponibilidad del controlador. FPS = 1000 × Δcuadros / Δms.
6. Registrar diferencia contra un reloj de referencia al confirmar y tras una noche. Registrar por separado el comportamiento en suspensión cuando se ensaye esa función. No inferirlo de la simulación.

## Carga y recuperación

Para recompilar desde la carpeta del proyecto:

```bash
arduino-cli compile --fqbn esp32:esp32:esp32c6:FlashSize=16M,CDCOnBoot=cdc --libraries /Users/fer/ESP32/arduino-libs --build-path "$PWD/build" .
```

Para volver a la 1.1, extraer el ZIP con canción en una carpeta nueva, entrar en su subcarpeta `BITO` y ejecutar `shasum -a 256 -c SHA256SUMS`. Usar los binarios extraídos sin recompilar. Para instalar la 1.2.0, usar en cambio la carpeta del proyecto actual.

Solo con la carga autorizada, cerrar el monitor, confirmar el puerto y ejecutar desde la carpeta elegida:

```bash
arduino-cli board list
arduino-cli upload -p /dev/cu.usbmodem101 --fqbn esp32:esp32:esp32c6:FlashSize=16M,CDCOnBoot=cdc --input-dir "$PWD/build" .
```
