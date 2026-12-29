# BITO 1.3.1 · Incubación y nacimiento

Dos compilaciones verificadas. Se cargó la de ensayo. El primer huevo nació con el editor abierto, sin animación. Fer confirmó el segundo nacimiento: preludio a los 170 s, transición a los 180 s (observada 10 ms después del umbral) y primer motivo a los 182,1 s. Sigue pendiente la incubación real de tres horas. Respaldo de la 1.3.1: `~/ESP32/BITO-1.3.1.zip`, 61 archivos comprobados, sin la partida NVS.

## Qué cambia

- `bito_incubacion.h` y `bito_identidad.h/.cpp`: las vidas nuevas empiezan en huevo (0). Se conserva la vista juvenil (2) de las fichas anteriores. Al cruzar 10.800.000 ms se pasa a niñez (1) y se guarda. La edad infantil es la edad acumulada menos ese umbral, incluso al reanudar tarde. No hay crecimiento posterior en esta versión.
- `BITO.ino`, `bito_cascaron.h` y `bito_toque.h`: balanceo, caricias filtradas, golpecitos, grieta y separación de las dos mitades. El niño parpadea, despliega hojas y conserva el suelo de la escena. El dibujo se reduce al 75 % con transformación inversa del toque. El reloj y los carteles no se escalan.
- `bito_audio.cpp` y `bito_canto.h`: tres llamadas suaves al comienzo del preludio y cuatro notas vinculadas a la canción. El audio no decide la etapa. No se reproducen efectos atrasados al despertar o reiniciar. No se enciende la pantalla para la eclosión. El bloqueo crítico sigue desactivado según el plan de calibración.

## Compilaciones

Arduino ESP32-C6, 16M, CDC. Ambos binarios usan 22.100 bytes de globales. Se comprobó qué nombre de espacio NVS contiene cada uno.

- Normal: `build`, 457.904 bytes, `bito_vida`, tres horas. SHA-256 `11360d9d37dea1203a36fd5be5f9dcb4d915c5e78fc448ce7585fb85d0842e34`.
- Ensayo: `build/ensayo`, 458.014 bytes, `bito_ensayo`, tres minutos. SHA-256 `3e4d252730f32e25c81ff1203d594f7ed4582922e56378b750b9a167e69a4444`. Compilar con `--build-property compiler.cpp.extra_flags=-DBITO_PRUEBA_INCUBACION` y su propio `--build-path`. También acorta las pausas habituales. Para cargar, elegir el `--input-dir` correspondiente.

El ensayo no escribe en la ficha normal. La memoria RTC es temporal y compartida; al volver a la versión normal por USB se puede recuperar el último punto de NVS, no necesariamente el último segundo. No apagar con PWR en modo normal para conservar el individuo actual.

## Verificación y prueba física

Pasaron los diez programas de `tests/` en modo normal y `tests/incubacion.cpp` también en modo rápido. Simulación de límites antes, durante y después del nacimiento, con y sin caricias, corrección de hora, noche, falta de audio, reanudación tardía y reinicio. No equivalen a tres horas reales en placa.

1. Cargar el ensayo y confirmar pronto una hora diurna. El tiempo corre desde la creación, incluso en el editor. Por USB a 115200, `!` debe mostrar `rapido=1`, `nacer_ms=180000` y `etapa=0`. Si ya hay una ficha de ensayo, comprobar su edad antes de iniciar otra prueba.
2. Observar balanceo, golpecitos desde 1:00, grieta desde 2:00, preludio a 2:50 y niño a 3:00. Verificar un único nacimiento, misma identidad, parpadeo, hojas, motivo y respuesta al toque. Probar `~R~` después: no debe volver a salir del huevo.
3. En otra vida de ensayo, probar muchas caricias y cambiar la hora a 21:59 antes del segundo minuto. Esperar la suspensión, agitar pasada la eclosión y verificar niño, silencio y `etapa_ms`. Comprobar que la edad incluye la suspensión. No forzar descarga.
4. Pendientes: validar contraste y fluidez en LCD, volumen, respuesta táctil, continuidad real y una incubación completa de tres horas sin intervención con una vida nueva autorizada.
