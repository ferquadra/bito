# BITO 1.3.0 · Identidad y continuidad

Cargada y probada parcialmente. `~R~` conservó por RTC al individuo turquesa, sus cuatro cuidados y felicidad 79. Tras PWR con USB se creó otro de color durazno, con cero cuidados y felicidad 70. Esto no prueba recuperación exclusivamente desde NVS. Respaldo verificado de fuentes y binarios: `~/ESP32/BITO-1.3.0.zip` (no incluye la partida de la placa). Hall, particiones, drivers y umbrales de batería sin cambios.

## Alcance

`bito_identidad.h/.cpp` define una ficha de 48 bytes y el generador v1. Se conserva la vista juvenil para evaluar el individuo antes de implementar la incubación. No se inicia un plazo de eclosión en esta versión. La 1.3.1 deberá distinguir la ficha juvenil existente de un huevo recién creado.

`BITO.ino` aplica seis paletas, cambios de hojas y ojos dentro de la misma silueta y cuatro temperamentos. `bito_audio.cpp` y `bito_canto.h` personalizan registro y separación de notas sin aumentar amplitud ni cambiar el tiempo total. La canción de 1.1 se genera con una semilla estable. Hay semillas independientes para tres temas y una preferencia, no tres composiciones todavía. Conservar el generador v1 y la composición anterior si se modifica el algoritmo.

`identidad.svg` es un boceto generado con `tools/lamina.cpp` usando los rasgos reales y dibujos simplificados de las cuatro edades, no una captura del firmware.

## Recuperación

`bito_arranque.h` registra causa y marca. Primera ficha si no hay registros. Con ficha válida se crea otra al detectar `ESP_RST_POWERON` sin marca ni ficha RTC válida. Un reinicio dudoso intenta conservar al individuo. El patrón no identifica la intención del usuario. No se probó el agotamiento total y sigue desactivado el bloqueo crítico experimental.

NVS `bito_vida`, claves `a` y `b`: revisión, CRC y verificación por relectura. El modo rápido usa `bito_ensayo` y otra etiqueta RTC. Una versión desconocida o un error de lectura bloquea la escritura. Si no hay una copia recuperable ante daño, `origen=provisional` no reemplaza los datos. `nvs=0` o `pendiente=1` requieren revisión.

`esp_timer_get_time()` alimenta dos acumuladores de 64 bits. La edad incluye light-sleep; la actividad excluye sueño y ajuste. Las caricias y cosquillas aceptadas por el límite de felicidad suman cuidados. Copia RTC cada segundo de ejecución y guardado en flash al crear, cada 15 minutos al volver al bucle y antes del reinicio USB `~R~`. No se despierta al personaje para escribir. Si se pierde la RTC, se recupera el último punto válido de flash, sin inventar el tiempo no medido. El reinicio puede volver a pedir hora.

## Verificación

Arduino ESP32-C6 16M CDC: programa 453.466 bytes (34 %), globales 22.076 (6 %). SHA-256 `b3f740f21a136fe36db9d75b56620761a38e801197f8febe9e3a4157019b9d6d`. Pasaron los nueve ejecutables `tests/*.cpp`, incluidos 512 individuos, 400 días con cambios de hora y ocho cruces de 32 bits, selección entre copias y corrupción de cada byte. Son pruebas locales, no escrituras reales en NVS.

## Prueba física pendiente

1. USB 115200, `!`: registrar `vida`, `origen`, `rev`, `nvs`, `pendiente`, tiempos y rasgos. Confirmar hora diurna, revisar color, ojos, hojas, caricia y cosquillas. Comparar `cuadros` y `ms` entre lecturas. Escuchar `g` dos veces con un gesto entre ambas.
2. En silencio y sin mantener BOOT, enviar `~R~`. Recuperar el mismo ID, rasgos y cuidados. Repetir con recarga controlada del firmware. Verificar la alternancia de revisiones después de 15 min.
3. Corregir a 23:30, esperar pantalla apagada y agitar. Comprobar silencio, mismo ID, edad que incluye suspensión y actividad que no la incluye. Reconectar USB sin apagar.
4. Solo al finalizar y con autorización, apagar con PWR y encender: debe cambiar `vida`, con cuidados en cero y felicidad inicial. Puede repetirse un color. No forzar la descarga.
