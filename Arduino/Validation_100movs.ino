#include <Mouse.h>

// Pinos
const int buttonPin = 2;     
const int indicatorLed = 8;  
const int powerOutput = 9;   

// Controle de estado
bool testRunning = false;
bool mouseEnabled = false;

int activationCount = 0;
unsigned long lastMillis = 0;
int step = 0;

const int totalActivations = 100;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(indicatorLed, OUTPUT);
  pinMode(powerOutput, OUTPUT);

  digitalWrite(indicatorLed, LOW);
  digitalWrite(powerOutput, LOW);
}

void loop() {

  // Só inicia quando botão físico for pressionado
  if (!testRunning && digitalRead(buttonPin) == LOW) {
    delay(50); // debounce
    if (digitalRead(buttonPin) == LOW) {

      if (!mouseEnabled) {
        Mouse.begin();       // Ativa mouse apenas agora
        mouseEnabled = true;
      }

      testRunning = true;
      activationCount = 0;
      step = 0;
      lastMillis = millis();

      digitalWrite(indicatorLed, HIGH);
    }
  }

  if (testRunning) {

    unsigned long currentMillis = millis();

    switch (step) {

      case 0:
        // Espera inicial de 10 segundos
        if (currentMillis - lastMillis >= 10000) {
          activateSystem();
          lastMillis = millis();
          step = 1;
        }
        break;

      case 1:
        // Mantém LED + buzzer ligados por 1 segundo
        if (currentMillis - lastMillis >= 1000) {
          deactivateSystem();
          activationCount++;
          lastMillis = millis();
          step = 2;
        }
        break;

      case 2:
        // Intervalo de 3 segundos entre disparos
        if (currentMillis - lastMillis >= 3000) {
          if (activationCount < totalActivations) {
            activateSystem();
            lastMillis = millis();
            step = 1;
          } else {
            digitalWrite(indicatorLed, LOW);
            testRunning = false;
          }
        }
        break;
    }
  }
}

void activateSystem() {
  digitalWrite(powerOutput, HIGH);

  // Clique esquerdo rápido
  Mouse.press(MOUSE_LEFT);
  delay(10);  // 10 ms garante detecção
  Mouse.release(MOUSE_LEFT);
}

void deactivateSystem() {
  digitalWrite(powerOutput, LOW);
}