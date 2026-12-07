#include <Arduino_FreeRTOS.h>

#define RED     6
#define YELLOW  7
#define BLUE    8        // hace de luz verde
#define BOTON   2

#define SEMAFORO_STACK  128   // no usa Serial
#define PEATON_STACK    192   // imprime: necesita más pila

#define T_VERDE_MS      4000
#define T_AMARILLO_MS   1000
#define T_ROJO_MS       4000
#define T_AVISO_MS      1000  // amarillo de aviso antes del cruce
#define T_CRUCE_MS      5000  // tiempo para que cruce el peatón
#define T_LECTURA_MS    50    // periodo de lectura del botón

enum Fase : uint8_t { VERDE, AMARILLO, ROJO };

// La escribe el semáforo y la lee el peatón. Es de 8 bits:
// en el AVR se lee y escribe en una sola instrucción.
volatile uint8_t faseActual = VERDE;

TaskHandle_t semaforo_Handle = NULL;
TaskHandle_t peaton_Handle   = NULL;

static void encender(uint8_t rojo, uint8_t amarillo, uint8_t verde)
{
  digitalWrite(RED, rojo);
  digitalWrite(YELLOW, amarillo);
  digitalWrite(BLUE, verde);
}

static const __FlashStringHelper *nombreFase(uint8_t f)
{
  if (f == VERDE)    return F("VERDE");
  if (f == AMARILLO) return F("AMARILLO");
  return F("ROJO");
}

// ---------------------------------------------------------------------------
// Semáforo (prioridad 1): no sabe que existe el botón.
// ---------------------------------------------------------------------------
void semaforoTask(void *pvParameters)
{
  (void) pvParameters;
  for (;;) {
    faseActual = VERDE;
    encender(LOW, LOW, HIGH);
    vTaskDelay(pdMS_TO_TICKS(T_VERDE_MS));

    faseActual = AMARILLO;
    encender(LOW, HIGH, LOW);
    vTaskDelay(pdMS_TO_TICKS(T_AMARILLO_MS));

    faseActual = ROJO;
    encender(HIGH, LOW, LOW);
    vTaskDelay(pdMS_TO_TICKS(T_ROJO_MS));
  }
}

// ---------------------------------------------------------------------------
// Peatón (prioridad 2): lee el botón, ejecuta el cruce y es la única
// tarea que usa Serial.
// ---------------------------------------------------------------------------
void peatonTask(void *pvParameters)
{
  (void) pvParameters;
  uint8_t  anterior      = HIGH;   // con INPUT_PULLUP, HIGH = suelto
  uint8_t  faseReportada = 0xFF;   // valor imposible: fuerza el primer reporte
  uint32_t cruces        = 0;

  for (;;) {
    vTaskDelay(pdMS_TO_TICKS(T_LECTURA_MS));

    // 1. Reportar cambios de fase del semáforo
    uint8_t f = faseActual;
    if (f != faseReportada) {
      faseReportada = f;
      Serial.print(F("Semaforo: "));
      Serial.println(nombreFase(f));
    }

    // 2. Detectar el flanco de bajada del botón
    uint8_t actual = digitalRead(BOTON);
    if (anterior == HIGH && actual == LOW) {
      cruces++;
      Serial.print(F(">> Boton presionado en fase "));
      Serial.println(nombreFase(f));

      vTaskSuspend(semaforo_Handle);
      Serial.println(F(">> Semaforo SUSPENDIDO"));

      encender(LOW, HIGH, LOW);               // aviso a los autos
      vTaskDelay(pdMS_TO_TICKS(T_AVISO_MS));

      encender(HIGH, LOW, LOW);               // autos en alto: cruza el peatón
      Serial.println(F(">> Cruce peatonal"));
      vTaskDelay(pdMS_TO_TICKS(T_CRUCE_MS));

      Serial.print(F(">> Semaforo REANUDADO. Cruces: "));
      Serial.println(cruces);
      vTaskResume(semaforo_Handle);
    }
    anterior = actual;
  }
}

void setup()
{
  Serial.begin(9600);

  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(BLUE, OUTPUT);
  pinMode(BOTON, INPUT_PULLUP);

  if (xTaskCreate(semaforoTask, "SEMAFORO", SEMAFORO_STACK, NULL, 1, &semaforo_Handle) != pdPASS)
    Serial.println(F("Error: no se creo la tarea SEMAFORO"));

  if (xTaskCreate(peatonTask, "PEATON", PEATON_STACK, NULL, 2, &peaton_Handle) != pdPASS)
    Serial.println(F("Error: no se creo la tarea PEATON"));

  Serial.println(F("Practica 11: presiona el boton para pedir el cruce."));
  // El planificador arranca solo al terminar setup().
}

void loop()
{
  // Corre en la tarea Idle (prioridad 0).
}
