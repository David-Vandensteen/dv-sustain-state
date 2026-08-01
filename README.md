# dv-dual-hold-state

Arduino library to trigger callbacks based on how long a button is held. Non-blocking, `millis()`-based, with up to two hold thresholds.

---

## Installation

### Via Arduino Library Manager (recommended)

1. Open the Arduino IDE.
2. Go to **Tools > Manage Libraries...**
3. Search for **dv_dual_hold_state**.
4. Click **Install**.

### Manual

1. Download this repository as a ZIP file.
2. In the Arduino IDE, go to **Sketch > Include Library > Add .ZIP Library...**
3. Select the downloaded ZIP file to install the library.

---

## Usage

### Include

```cpp
#include <dv_dual_hold_state.h>
```

### Constructor

Two forms are available:

```cpp
// Inline initialization
DV_DualHoldState holdState(delay1, callback1, delay2, callback2);

// Deferred initialization (useful for global objects)
DV_DualHoldState holdState;
holdState.init(delay1, callback1, delay2, callback2);
```

All callbacks have the signature `void (*callback)(void*)`. Contexts are optional trailing arguments, defaulting to `nullptr`.

| Parameter | Description |
|---|---|
| `delay1` | Time in milliseconds before `callback1` fires |
| `callback1` | `void (*)(void*)` called after `delay1` ms of continuous hold |
| `delay2` | Time in milliseconds from press start before `callback2` fires |
| `callback2` | `void (*)(void*)` — omit to use a single threshold |
| `context1` | Pointer passed to `callback1` — optional, defaults to `nullptr` |
| `context2` | Pointer passed to `callback2` — optional, defaults to `nullptr` |

> The second event is disabled by passing `callback2 = nullptr`. A `delay2` of `0` is valid and fires immediately on press.

### Without context

```cpp
void onHold500(void*) { Serial.println("500ms!"); }

holdState.init(500, onHold500, 1000, onHold1000);
```

### With context (`this`)

```cpp
static void onStopHold(void* ctx) {
  static_cast<MyClass*>(ctx)->handleStop();
}

holdState.init(500, onStopHold, 1000, onResetHold, this);
```

### `update(bool state)`

Call this every `loop()` iteration. Pass `true` while the button is held, `false` when released.

On release (`false`), the internal state resets automatically — ready for the next press.

---

## Example

```cpp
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
    500, onHold500, nullptr,
    1000, onHold1000, nullptr
  );
}

void loop() {
  bool pressed = digitalRead(BUTTON_PIN) == LOW;
  holdState.update(pressed);
}
```

With this setup:
- Hold the button for **500 ms** → `onHold500()` fires
- Keep holding until **1000 ms** → `onHold1000()` fires
- Release → state resets, ready for next press

---

## API

| Method | Description |
|---|---|
| `DV_DualHoldState()` | Default constructor — configure later with `init()` |
| `DV_DualHoldState(delay1, cb1, delay2, cb2, ctx1, ctx2)` | Inline constructor |
| `init(delay1, cb1, delay2, cb2, ctx1, ctx2)` | Configure or reconfigure — resets all internal state |
| `update(bool state)` | Drive the state machine — call every `loop()` |

---

## Notes

- Fully non-blocking — no `delay()` used internally.
- `millis()` overflow-safe: deadlines are computed as absolute timestamps and compared with unsigned arithmetic.
- The object can be reused across multiple presses without re-instantiation.

---

## License

See [LICENSE](LICENSE).