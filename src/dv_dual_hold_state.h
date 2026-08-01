#ifndef DV_DUAL_HOLD_STATE_H
#define DV_DUAL_HOLD_STATE_H
#include <Arduino.h>

class DV_DualHoldState {
  public:
    static constexpr uint8_t MAX_EVENTS = 2;

    DV_DualHoldState();
    DV_DualHoldState(
      unsigned long delay1,
      void (*callback1)(void*),
      unsigned long delay2 = 0,
      void (*callback2)(void*) = nullptr,
      void* context1 = nullptr,
      void* context2 = nullptr
    );
    void init(
      unsigned long delay1,
      void (*callback1)(void*),
      unsigned long delay2 = 0,
      void (*callback2)(void*) = nullptr,
      void* context1 = nullptr,
      void* context2 = nullptr
    );

    void update(bool state);

  private:
    struct Event {
      unsigned long delay = 0;
      unsigned long deadline = 0;
      bool isTriggered = false;
      void (*callback)(void*) = nullptr;
      void* context = nullptr;
    };

    uint8_t _eventCount = 0;
    Event _events[MAX_EVENTS];
    bool _isInitialized = false;
    bool _allTriggered = false;
};

#endif