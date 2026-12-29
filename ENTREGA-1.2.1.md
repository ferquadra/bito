# BITO 1.2.1 · rutina y sueño visible

Compilada para ESP32-C6, sin cargar. La 1.2.0 instalada registró 21,2 FPS y 191.896 bytes libres en una muestra diurna de 6 s. En la placa, el amplificador se apagó al cruzar las 22:00 y rechazó otro pedido. A las 08:00 se rehabilitó el audio sin eventos acumulados. Fer confirmó el corte limpio y el trino manual de las 08:00:05.

## Integración

`bito_descanso.h` clasifica por hora local y mide la animación con tiempo monotónico. `BITO.ino` compone la pose sobre el lienzo existente, retira el cartel, limpia las lágrimas y cancela gestos al dormir. El reloj y el bloqueo de audio se conservan. `bito_mensajes.h` permite «Tengo sueñito» solo en un turno espontáneo normal de somnolencia. Se respeta el historial. No hay suspensión ni despertar por movimiento.

Arduino CLI 1.6.1 y Arduino-ESP32 4.0.0: 403.338 bytes de programa (30 %) y 19.824 bytes de variables globales (6 %). SHA-256 de `build/BITO.ino.bin`: `f22925561129035aede929f02f97d35e64f60c0409f7e3dc9e6b18a6d6ff9f99`.

Pasaron `tests/descanso.cpp` (cada segundo del día, 45 s, medianoche, desbordamiento de `millis()`, despertar y correcciones), `tests/mensajes.cpp` (incluye la frase nueva), `tests/reloj.cpp`, `tests/toque.cpp` y `tests/canto.cpp`.

## Prueba física pendiente

1. De día, comprobar gestos y canción. Desde las 20:00 observar más pausas y ausencia de saltos espontáneos. Las cosquillas siguen permitiendo saltos.
2. Ajustar 21:59. Observar hojas, cabeceo y bostezo. Al cruzar las 22:00 comprobar cierre de ojos, silencio, sonrisa tranquila, respiración y ausencia de restos de cartel, canto o lágrimas. El toque no debe despertarlo.
3. A los 45 s de sueño comprobar que se apaga la luz. Abrir el reloj con + y − durante 3 s. Fijar 07:59: debe aparecer ya dormido, quedar oscuro 15 s al final del minuto y despertar a las 08:00 con un estiramiento, sin ráfaga de eventos.
4. Probar 23:59 → 00:00 sin reencendido. Corregir a mediodía: debe ir directo a la escena normal. Comparar FPS y memoria mediante `!` en vigilia. Verificar deriva nocturna contra un reloj de referencia.

## Carga y recuperación

Con autorización, seguir los comandos de `ENTREGA-1.2.0.md` desde el proyecto para instalar 1.2.1. Para recuperar 1.2.0 descomprimir `~/ESP32/BITO-1.2.0.zip` en una carpeta nueva, entrar en `BITO`, ejecutar `shasum -a 256 -c SHA256SUMS` y cargar desde ese `build` sin recompilar. Se verificaron 30 archivos extraídos. SHA-256 del ZIP: `37a330677d102d8f8e4c6d6f71b00f9eeced9fbfaca975ba785de0dca063d75e`.
