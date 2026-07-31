#include <Arduino.h>
#include <dv_dual_hold_state.h>

static const int BUTTON_PIN = 2;

void onHold500() {
  Serial.println("Held for 500ms!");
}

void onHold1000() {
  Serial.println("Held for 1000ms!");
}

static DV_DualHoldState holdState(
  500,
  onHold500,
  1000,
  onHold1000
);

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
}

void loop() {
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  holdState.update(pressed);
}
