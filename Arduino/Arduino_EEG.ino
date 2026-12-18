#include <Keyboard.h>

// Pinos
const int buttonPin = 2;
const int powerOutput = 9; // TIP122 (LED + sirene + giroflex)
const int buzzerPin = 10;  // buzzer direto

// Controle
bool testRunning = false;
int step = -1;
unsigned long lastMillis = 0;

void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(powerOutput, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  digitalWrite(powerOutput, LOW);
  digitalWrite(buzzerPin, LOW);

  Keyboard.begin();
}

void loop() {
  // Espera botão
  if (!testRunning && digitalRead(buttonPin) == LOW) {
    delay(50);
    if (digitalRead(buttonPin) == LOW) {
      testRunning = true;
      step = -1;
      lastMillis = millis();
    }
  }

  if (testRunning) {
    unsigned long currentMillis = millis();

    switch (step) {

      case -1: // disparo imediato
        trigger();
        lastMillis = millis();
        step = 0;
        break;

      case 0: // 29s
        if (currentMillis - lastMillis >= 29000) {
          trigger();
          lastMillis = millis();
          step = 1;
        }
        break;

      case 1: // 9s
        if (currentMillis - lastMillis >= 9000) {
          trigger();
          lastMillis = millis();
          step = 2;
        }
        break;

      case 2:
      case 3:
      case 4:
      case 5:
        if (currentMillis - lastMillis >= 19000) {
          trigger();
          lastMillis = millis();
          step++;
        }
        break;

      case 6:
        testRunning = false;
        break;
    }
  }
}

// 🔔 DISPARO COMPLETO
void trigger() {
  digitalWrite(powerOutput, HIGH); // LED + sirene + giroflex
  tone(buzzerPin, 4000);           // 🔊 buzzer forte
  Keyboard.write('1');

  delay(1000);

  digitalWrite(powerOutput, LOW);
  noTone(buzzerPin);
}