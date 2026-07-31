#include <Arduino.h>
#include <dv_dual_hold_state.h>

static bool event1Triggered = false;
static bool event2Triggered = false;
static bool event3Triggered = false;

static unsigned long event1Time = 0;
static unsigned long event2Time = 0;
static unsigned long event3Time = 0;

void onEvent1() {
	event1Triggered = true;
	event1Time = millis();
	Serial.print("Event 1 triggered at ");
	Serial.println(event1Time);
}

void onEvent2() {
	event2Triggered = true;
	event2Time = millis();
	Serial.print("Event 2 triggered at ");
	Serial.println(event2Time);
}

void onEvent3() {
	event3Triggered = true;
	event3Time = millis();
	Serial.print("Event 3 triggered at ");
	Serial.println(event3Time);
}

static DV_DualHoldState sustainState(500, onEvent1, 1200, onEvent2);

void assertBool(const char *label, bool expected, bool actual) {
	Serial.print(label);
	Serial.print(" -> expected=");
	Serial.print(expected ? "true" : "false");
	Serial.print(", actual=");
	Serial.print(actual ? "true" : "false");
	Serial.print(" : ");
	Serial.println(expected == actual ? "PASS" : "FAIL");
}

void assertMinDelay(const char *label, unsigned long minExpected, unsigned long actual) {
	Serial.print(label);
	Serial.print(" -> expected >= ");
	Serial.print(minExpected);
	Serial.print("ms, actual=");
	Serial.print(actual);
	Serial.print("ms : ");
	Serial.println(actual >= minExpected ? "PASS" : "FAIL");
}

void setup() {
	Serial.begin(115200);
	while (!Serial) {
		delay(10);
	}

	Serial.println("DV_DualHoldState test start");
	Serial.println("Configured events = 2");
}

void loop() {
	sustainState.update(true);

	static bool reported = false;
	if (reported) {
		delay(1000);
		return;
	}

	// Wait long enough so events 1 and 2 should have fired.
	if (millis() < 2500) {
		return;
	}

	reported = true;
	Serial.println();
	Serial.println("Asserts:");

	assertBool("Event 1 should trigger", true, event1Triggered);
	assertBool("Event 2 should trigger", true, event2Triggered);
	assertBool("Event 3 should not trigger (not configured)", false, event3Triggered);

	if (event1Triggered) {
		assertMinDelay("Event 1 delay", 500, event1Time);
	}
	if (event2Triggered) {
		assertMinDelay("Event 2 delay", 1200, event2Time);
	}

	Serial.println("Test done.");
}
