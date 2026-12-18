#include <Mouse.h>

const int buttonPin = 2;
const int ciclos = 4;
const unsigned long debounceMillis = 50;

bool running = false;
bool armed = false;

int lastReading = HIGH;
unsigned long lastChangeTime = 0;
bool pressCandidate = false;

unsigned long t0;
int cicloAtual = 0;
int etapa = 0;

// ===============================
// DUPLO CLIQUE (TRIGGER)
// ===============================
void mouseDoubleClick() {
  Mouse.press(MOUSE_LEFT);
  Mouse.release(MOUSE_LEFT);

  Mouse.press(MOUSE_LEFT);
  Mouse.release(MOUSE_LEFT);
}

// ===============================
// Setup
// ===============================
void setup() {
  pinMode(buttonPin, INPUT_PULLUP);
  Mouse.begin();
  Serial.begin(115200);

  lastReading = digitalRead(buttonPin);
  lastChangeTime = millis();
  pressCandidate = false;
  armed = false;

  Serial.println("Arduino Mouse OK. Aguardando botão solto para armar...");
}

// ===============================
// Detecção de clique físico
// ===============================
bool detectClick() {
  int reading = digitalRead(buttonPin);

  if (reading != lastReading) {
    lastChangeTime = millis();
    lastReading = reading;
  }

  if ((millis() - lastChangeTime) < debounceMillis) return false;

  if (!armed) {
    if (reading == HIGH) {
      armed = true;
      Serial.println("Botão armado.");
    }
    return false;
  }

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
// Loop principal (espelhado)
// ===============================
void loop() {

  if (!running && detectClick()) {
    running = true;
    cicloAtual = 0;
    etapa = 0;
    t0 = millis();
    Serial.println("Iniciando sequência (Mouse)...");
  }

  if (!running) return;

  unsigned long agora = millis();

  switch (etapa) {

    // ---------- PONTO 0 ----------
    case 0:
      Serial.print("Ciclo ");
      Serial.print(cicloAtual + 1);
      Serial.println(" - Ponto 0 (trigger mouse)");

      mouseDoubleClick();      // ✅ TRIGGER NO INÍCIO DOS 2000 ms
      etapa = 1;
      t0 = agora;
      break;

    // ---------- 2000 ms ----------
    case 1:
      if (agora - t0 >= 2000) {
        etapa = 2;
        t0 = agora;
      }
      break;

    // ---------- espera até 25 s ----------
    case 2:
      if (agora - t0 >= 23000) {
        etapa = 3;
      }
      break;

    // ---------- PONTO 1 ----------
    case 3:
      Serial.println("Ponto 1 (trigger mouse)");

      mouseDoubleClick();      // ✅ TRIGGER NO INÍCIO DOS 2000 ms
      etapa = 4;
      t0 = agora;
      break;

    // ---------- 2000 ms ----------
    case 4:
      if (agora - t0 >= 2000) {
        etapa = 5;
        t0 = agora;
      }
      break;

    // ---------- espera até 20 s ----------
    case 5:
      if (agora - t0 >= 18000) {
        etapa = 6;
      }
      break;

    // ---------- PONTO 2 (SEM TRIGGER) ----------
    case 6:
      Serial.println("Ponto 2 (sem trigger)");
      etapa = 7;
      t0 = agora;
      break;

    case 7:
      if (agora - t0 >= 2000) {
        cicloAtual++;
        if (cicloAtual >= ciclos) {
          etapa = 8;
        } else {
          etapa = 0;
        }
      }
      break;

    // ---------- FIM ----------
    case 8:
      Serial.println("Fim da coleta");
      etapa = 9;
      t0 = agora;
      break;

    case 9:
      if (agora - t0 >= 2000) {
        running = false;
        armed = false;
        Serial.println("Finalizado. Solte o botão.");
      }
      break;
  }
}
