#include "Adafruit_TinyUSB.h"

Adafruit_USBD_HID usb_hid;

uint8_t const desc_hid_report[] = {
  TUD_HID_REPORT_DESC_KEYBOARD()
};

#define BUTTON_3_PIN 1
#define BUTTON_2_PIN 2

const unsigned long KEY_PRESS_TIME = 100;
const unsigned long DEBOUNCE_TIME = 30;
const unsigned long COOLDOWN_TIME = 3000;
const unsigned long HOLD_TIME = 3000;

struct Button {
  uint8_t pin;
  uint8_t key;

  bool rawState;
  bool stableState;

  unsigned long rawChangedAt;
  unsigned long lastPressTime;

  bool active;
  bool pending;

  unsigned long pressStart;
  unsigned long pendingAt;

  bool holding;
  unsigned long holdStart;
};

Button button3 = {
  BUTTON_3_PIN, HID_KEY_3,
  HIGH, HIGH, 0, 0,
  false, false, 0, 0,
  false, 0
};

Button button2 = {
  BUTTON_2_PIN, HID_KEY_2,
  HIGH, HIGH, 0, 0,
  false, false, 0, 0,
  false, 0
};

Button* activeButton = nullptr;

void updateKeyboardReport() {
  uint8_t keycode[6] = {0};

  if (activeButton != nullptr) {
    keycode[0] = activeButton->key;
  }

  usb_hid.keyboardReport(0, 0, keycode);
}

void startKeyPress(Button &button) {
  button.pending = false;
  button.active = true;
  button.pressStart = millis();

  activeButton = &button;

  updateKeyboardReport();
}

void startNextButton() {
  if (activeButton != nullptr) {
    return;
  }

  Button* nextButton = nullptr;

  if (button3.pending && button2.pending) {
    if (button3.pendingAt <= button2.pendingAt) {
      nextButton = &button3;
    } else {
      nextButton = &button2;
    }
  } else if (button3.pending) {
    nextButton = &button3;
  } else if (button2.pending) {
    nextButton = &button2;
  }

  if (nextButton != nullptr) {
    startKeyPress(*nextButton);
  }
}

void checkButton(Button &button) {
  unsigned long now = millis();

  bool reading = digitalRead(button.pin);

  if (reading != button.rawState) {
    button.rawState = reading;
    button.rawChangedAt = now;
  }

  if (
    reading != button.stableState &&
    now - button.rawChangedAt >= DEBOUNCE_TIME
  ) {
    button.stableState = reading;

    if (button.stableState == LOW) {
      button.holding = true;
      button.holdStart = now;
    } else {
      button.holding = false;
    }
  }

  if (
    button.holding &&
    !button.pending &&
    now - button.holdStart >= HOLD_TIME
  ) {
    button.holding = false;

    if (now - button.lastPressTime >= COOLDOWN_TIME) {
      button.lastPressTime = now;

      button.pending = true;
      button.pendingAt = now;
    }
  }
}

void checkKeyRelease() {
  if (activeButton == nullptr) {
    return;
  }

  unsigned long now = millis();

  if (now - activeButton->pressStart >= KEY_PRESS_TIME) {
    activeButton->active = false;
    activeButton = nullptr;

    updateKeyboardReport();

    startNextButton();
  }
}

void setup() {
  pinMode(BUTTON_3_PIN, INPUT_PULLUP);
  pinMode(BUTTON_2_PIN, INPUT_PULLUP);

  usb_hid.setReportDescriptor(
    desc_hid_report,
    sizeof(desc_hid_report)
  );

  usb_hid.begin();

  while (!TinyUSBDevice.mounted()) {
    delay(10);
  }
}

void loop() {
  checkButton(button3);
  checkButton(button2);

  checkKeyRelease();

  startNextButton();

  delay(1);
}