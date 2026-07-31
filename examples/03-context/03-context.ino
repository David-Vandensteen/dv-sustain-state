#include <Arduino.h>
#include <dv_dual_hold_state.h>

static const int BUTTON_PIN = 2;

struct MyContext {
  const char* name;
};

static MyContext ctx = { "button1" };
static DV_DualHoldState holdState;

void setup() {
  Serial.begin(115200);
  pinMode(BUTTON_PIN, INPUT_PULLUP);

  holdState.init(
    500,  [](void* c) { Serial.print(static_cast<MyContext*>(c)->name); Serial.println(": 500ms"); },
    1500, [](void* c) { Serial.print(static_cast<MyContext*>(c)->name); Serial.println(": 1500ms"); },
    &ctx, &ctx
  );
}

void loop() {
  holdState.update(digitalRead(BUTTON_PIN) == LOW);
}
