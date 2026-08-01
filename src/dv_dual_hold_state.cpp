#include <Arduino.h>
#include <dv_dual_hold_state.h>

DV_DualHoldState::DV_DualHoldState() {}

DV_DualHoldState::DV_DualHoldState(
	unsigned long delay1,
	void (*callback1)(void*),
	unsigned long delay2,
	void (*callback2)(void*),
	void* context1,
	void* context2
) {
	init(delay1, callback1, delay2, callback2, context1, context2);
}

void DV_DualHoldState::init(
  unsigned long delay1,
  void (*callback1)(void*),
  unsigned long delay2,
  void (*callback2)(void*),
  void* context1,
  void* context2
) {
  _eventCount = 0;
  _isInitialized = false;
  _allTriggered = false;

  for (uint8_t i = 0; i < MAX_EVENTS; ++i) {
    _events[i].isTriggered = false;
    _events[i].deadline = 0;
    _events[i].callback = nullptr;
    _events[i].context = nullptr;
  }

  if (callback1 != nullptr) {
    _events[_eventCount].delay = delay1;
    _events[_eventCount].callback = callback1;
    _events[_eventCount].context = context1;
    ++_eventCount;
  }

  if (_eventCount < MAX_EVENTS && callback2 != nullptr) {
    _events[_eventCount].delay = delay2;
    _events[_eventCount].callback = callback2;
    _events[_eventCount].context = context2;
    ++_eventCount;
  }
}

void DV_DualHoldState::update(bool state) {
	if (!state) {
		for (uint8_t i = 0; i < _eventCount; ++i) {
			_events[i].isTriggered = false;
			_events[i].deadline = 0;
		}
		_isInitialized = false;
		_allTriggered = false;
		return;
	}

	if (_allTriggered) return;

	if (!_isInitialized) {
		const unsigned long startTime = millis();
		for (uint8_t i = 0; i < _eventCount; ++i) {
			_events[i].deadline = startTime + _events[i].delay;
		}
		_isInitialized = true;
	}

	const unsigned long now = millis();
	bool allDone = true;
	for (uint8_t i = 0; i < _eventCount; ++i) {
		Event &event = _events[i];
		if (!event.isTriggered) {
			if (now >= event.deadline) {
				event.isTriggered = true;
				if (event.callback != nullptr) {
					event.callback(event.context);
				}
			} else {
				allDone = false;
			}
		}
	}
	_allTriggered = allDone;
}
