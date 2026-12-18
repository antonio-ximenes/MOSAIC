#include <Keyboard.h>

const int buttonPin = 2;
const int buzzerPin = 3;
const int ciclos = 4;
const unsigned long debounceMillis = 50;

bool running = false;
bool armed = false;              // 🔒 só aceita clique quando armado

int lastReading = HIGH;
unsigned long lastChangeTime = 0;
bool pressCandidate = false;

unsigned long t0;
int cicloAtual = 0;
int etapa = 0;

// ===============================
// Setup
// ===============================
void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW);

  Serial.begin(115200);
  Keyboard.begin();

  lastReading = digitalRead(buttonPin);
  lastChangeTime = millis();
  pressCandidate = false;
  armed = false;

  Serial.println("Arduino OK. Aguardando botão solto para armar...");
}

// ===============================
// Detecção de clique físico (ROBUSTA)
// ===============================
bool detectClick() {
  int reading = digitalRead(buttonPin);

  // debounce básico
  if (reading != lastReading) {
    lastChangeTime = millis();
    lastReading = reading;
  }

  if ((millis() - lastChangeTime) < debounceMillis) return false;

  // 🔒 etapa de armação
  if (!armed) {
    if (reading == HIGH) {
      armed = true;
      Serial.println("Botão armado. Aguardando clique.");
    }
    return false;
  }

  // detecção real de clique
  if (reading == LOW && !pressCandidate) {
    pressCandidate = true;
  }
  else if (reading == HIGH && pressCandidate) {
    pressCandidate = false;
    return true;
  }

  return false;
}

// ===============================
// Controle do buzzer
// ===============================
void startBuzzer(int freq) {
  tone(buzzerPin, freq);
}

void stopBuzzer() {
  noTone(buzzerPin);
}

// ===============================
// Loop principal
// ===============================
void loop() {

  if (!running && detectClick()) {
    running = true;
    cicloAtual = 0;
    etapa = 0;
    t0 = millis();
    Serial.println("Iniciando sequência...");
  }

  if (!running) return;

  unsigned long agora = millis();

  switch (etapa) {

    case 0:
      Serial.print("Ciclo ");
      Serial.print(cicloAtual + 1);
      Serial.println(" - Ponto 0");

      startBuzzer(4000);
      Keyboard.press(KEY_F1);
      delay(50);
      Keyboard.releaseAll();

      etapa = 1;
      t0 = agora;
      break;

    case 1:
      if (agora - t0 >= 2000) {
        stopBuzzer();
        etapa = 2;
        t0 = agora;
      }
      break;

    case 2:
      if (agora - t0 >= 23000) {
        etapa = 3;
      }
      break;

    case 3:
      Serial.println("Ponto 1");

      startBuzzer(4000);
      Keyboard.press(KEY_F1);
      delay(50);
      Keyboard.releaseAll();

      etapa = 4;
      t0 = agora;
      break;

    case 4:
      if (agora - t0 >= 2000) {
        stopBuzzer();
        etapa = 5;
        t0 = agora;
      }
      break;

    case 5:
      if (agora - t0 >= 18000) {
        etapa = 6;
      }
      break;

    case 6:
      Serial.println("Ponto 2");

      startBuzzer(4000);
      etapa = 7;
      t0 = agora;
      break;

    case 7:
      if (agora - t0 >= 2000) {
        stopBuzzer();
        cicloAtual++;

        if (cicloAtual >= ciclos) {
          etapa = 8;
        } else {
          etapa = 0;
        }
      }
      break;

    case 8:
      Serial.println("Fim da coleta");

      startBuzzer(2000);
      etapa = 9;
      t0 = agora;
      break;

    case 9:
      if (agora - t0 >= 2000) {
        stopBuzzer();
        running = false;
        armed = false;   // 🔒 exige novo repouso do botão
        Serial.println("Finalizado. Solte o botão para novo ciclo.");
      }
      break;
  }
}
