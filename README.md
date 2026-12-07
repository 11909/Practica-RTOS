# Practica-RTOS: Semáforo peatonal con FreeRTOS

[![Abrir simulación en Wokwi](https://img.shields.io/badge/Abrir_simulación_en-Wokwi-2ea44f?style=for-the-badge)](https://wokwi.com/projects/482718581290296321)

Semáforo peatonal a escala hecho con Arduino UNO y FreeRTOS. El semáforo repite la secuencia Verde → Amarillo → Rojo y, como en los semáforos peatonales reales, tiene un botón para que el peatón pida el paso.

**Instituto Politécnico Nacional · Escuela Superior de Cómputo**
Embedded Systems · Grupo 6CM5 - Impartida por: Miguel Angel Aleman Arce

Tarea: Creación de un ejercicio de la creación de una tarea en RTOS.

Realizado por:
- Mendez Rosales Miguel Angel

## Descripción

La práctica retoma el armado común de las prácticas de FreeRTOS del curso: 3 LEDs con sus resistencias y la placa Arduino. Esas prácticas se centraron en la gestión de tareas en FreeRTOS, pero el circuito solo tenía salidas.

Esta práctica agrega un push button, de modo que el circuito tiene entradas y salidas. Al presionar el botón, la tarea del peatón detiene al semáforo, ejecuta la secuencia de cruce y después lo reanuda.

## Hardware

| Componente | Cantidad | Conexión |
| --- | --- | --- |
| Arduino UNO | 1 | — |
| LED rojo | 1 | Pin 6 |
| LED amarillo | 1 | Pin 7 |
| LED azul (hace de luz verde) | 1 | Pin 8 |
| Resistencia 220 Ω | 3 | Una en serie con cada LED |
| Push button | 1 | Entre el pin 2 y GND (usa la pull-up interna) |

## Tareas de FreeRTOS

Las dos tareas se crean con `xTaskCreate()` en `setup()`.

| Tarea | Prioridad | Función |
| --- | --- | --- |
| `semaforoTask` | 1 | Recorre las fases verde (4 s), amarillo (1 s) y rojo (4 s). Cada fase enciende sus LEDs con `encender()` y espera con `vTaskDelay()`. |
| `peatonTask` | 2 | Revisa el botón cada 50 ms e imprime en el Monitor Serie cada cambio de fase. Al presionar el botón suspende al semáforo con `vTaskSuspend()`, pone el amarillo 1 s y el rojo 5 s para el cruce, y lo reanuda con `vTaskResume()`. |

La función `encender()` recibe tres parámetros (rojo, amarillo, verde) que indican qué LEDs se encienden o se apagan.

Al reanudarse, el semáforo continúa donde se quedó. Como la espera que tenía pendiente se cancela, pasa de inmediato a la siguiente fase.

## Estructura del repositorio

```
Practica-RTOS/
├── README.md
├── Reporte_MRMA.docx          Reporte de la práctica, con capturas de la simulación
└── Semaforo_peatonal/
    ├── Semaforo_peatonal.ino  Código que se compila y ejecuta en el Arduino UNO
    ├── diagram.json           Diagrama de componentes para Wokwi
    └── libraries.txt          Librerías de Wokwi (solo FreeRTOS)
```

## Cómo ejecutarla

**En Wokwi:** abre la simulación con el botón de arriba y presiona Play. El Monitor Serie, debajo del Arduino, muestra la fase actual. Al presionar el botón aparece `>> Boton presionado en fase VERDE`.

**En Arduino IDE:**
1. Instala la librería **FreeRTOS** de Phillip Stevens (feilipu) desde el gestor de librerías.
2. Abre `Semaforo_peatonal/Semaforo_peatonal.ino`.
3. Selecciona la placa Arduino UNO, compila y sube el sketch.
4. Abre el Monitor Serie a 9600 baudios.
