#include "buttons.h"
#include "pins.h"
#include <Arduino.h>

namespace {
struct ButtonState {
    bool lastReading = HIGH;
    bool stableReading = HIGH;
    unsigned long lastChange = 0;
};

ButtonState up_button;
ButtonState down_button;
ButtonState middle_button;
ButtonState left_button;
ButtonState right_button;

bool button_pressed(int pin, ButtonState& state) {
    const bool reading = digitalRead(pin);
    const unsigned long now = millis();

    if (reading != state.lastReading) {
        state.lastReading = reading;
        state.lastChange = now;
    }

    if (now - state.lastChange >= 40 && reading != state.stableReading) {
        state.stableReading = reading;
        return state.stableReading == LOW;
    }

    return false;
}
}

void buttons_init() {
    pinMode(PIN_BTN_CIMA, INPUT_PULLUP);
    pinMode(PIN_BTN_BAIXO, INPUT_PULLUP);
    pinMode(PIN_BTN_MEIO, INPUT_PULLUP);
    pinMode(PIN_BTN_ESQ, INPUT_PULLUP);
    pinMode(PIN_BTN_DIR, INPUT_PULLUP);
}

bool buttons_is_up_pressed() {
    return button_pressed(PIN_BTN_CIMA, up_button);
}

bool buttons_is_down_pressed() {
    return button_pressed(PIN_BTN_BAIXO, down_button);
}

bool buttons_is_middle_pressed() {
    return button_pressed(PIN_BTN_MEIO, middle_button);
}

bool buttons_is_left_pressed() {
    return button_pressed(PIN_BTN_ESQ, left_button);
}

bool buttons_is_right_pressed() {
    return button_pressed(PIN_BTN_DIR, right_button);
}