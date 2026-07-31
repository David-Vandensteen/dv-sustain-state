#include <Arduino.h>
#include <dv_dual_hold_state.h>

static DV_DualHoldState holdState;
static const int BUTTON_PIN = 2;

void onHold500(void*) {
  Serial.println("Held for 500ms!");
}

void onHold1000(void*) {
  Serial.println("Held for 1000ms!");
}

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  holdState.init(
    500,
    onHold500,
    1000,
    onHold1000
  );
}

void loop() {
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  holdState.update(pressed);
}
