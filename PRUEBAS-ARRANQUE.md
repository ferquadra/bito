# Continuidad previa a 1.3 · 28/12/2026

Waveshare ESP32-C6, BITO 1.2.4 con `bito_arranque.h`. Lecturas de `!` a 115200. La marca RTC es una sonda, no una identidad. `rtc_previa` describe el último arranque, no se recalcula al consultar.

- Primera carga del diagnóstico: `reset=11 rtc_previa=0 serie_rtc=0b9e0984 arranque=1`. El firmware anterior no tenía sonda.
- Reinicio por software (`~R~`): `reset=3 rtc_previa=1 serie_rtc=0b9e0984 arranque=2`. Volvió a pedir hora.
- Recarga del mismo binario: `reset=11 rtc_previa=1 serie_rtc=0b9e0984 arranque=3`. No garantiza retención si cambia la distribución de memoria.
- PWR sin USB, encendido a batería y reconexión: `reset=1 rtc_previa=0 serie_rtc=cae834ce arranque=1`.
- Desconectar y reconectar USB sin apagar: misma serie y arranque, tiempo de ejecución de 16 a 71 s, hora configurada.
- Suspensión y despertar por agitación: misma serie y arranque, 176 s de ejecución, `ciclos=1 agitaciones=1 errores=0 sonido=0 PA=0`.
- PWR con USB conectado: desapareció el puerto. Al encender con PWR sin retirar el cable: `reset=1 rtc_previa=0 serie_rtc=1f2790dc arranque=1`, sin hora.

Los dos apagados por PWR dieron el mismo patrón, distinto de los reinicios ensayados. No identifica la intención ni demuestra cómo responde la placa al agotarse la batería. Esa prueba sigue postergada. No descartar la ficha por una marca ausente aislada ni por una causa dudosa. El diagnóstico no crea huevos ni borra fichas.
