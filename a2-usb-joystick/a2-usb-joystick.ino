// usb host shield
#include <usbhid.h>
#include <hiduniversal.h>
#include <usbhub.h>
#include <SPI.h>
#include "calibration.h"
#include "hidjoystickrptparser.h"

#define JOYSTICK_LOGGING
#ifdef JOYSTICK_LOGGING
#define LOG(message)      (Serial.print(message))
#define LOG_HEX(hex)      (Serial.print(hex, HEX))
#define LOG_LINE(message) (Serial.println(message))
#else
#define LOG(message)
#define LOG_HEX(hex)
#define LOG_LINE(message)
#endif

#undef _LED_ENABLED
//#define _LED_ENABLED
#ifdef _LED_ENABLED
#define LED_INIT()        (pinMode(LED_BUILTIN, OUTPUT))
#define LED_ON()          (digitalWrite(LED_BUILTIN, HIGH))
#define LED_OFF()         (digitalWrite(LED_BUILTIN, LOW))
#else
#define LED_INIT()
#define LED_ON()
#define LED_OFF()
#endif

//
// nano pins
// 2..8, A0..A5: digital input/output
// A6..A7: not available on nano, only analog input
// 1..2: used for serial debug output(RX/TX)
//

// A2E GAME PORT

#define PIN_A2_BTN0 5
#define PIN_A2_BTN1 6
#define PIN_A2_BTN2 7
#define PIN_A2_BTN3 8
#define PIN_A2_ANN0 A0
#define PIN_A2_ANN1 A1
#define PIN_A2_ANN2 A2
#define PIN_A2_ANN3 A3
#define PIN_A2_STROBE A5 // input

// USB host shield

#define PIN_UHS_INT   9
#define PIN_UHS_SS    10
#define PIN_UHS_MOSI  11
#define PIN_UHS_MISO  12
#define PIN_UHS_SCK   13

// MCP42100 POT

#define PIN_POT_CS 2
#define PIN_POT_SCK 3
#define PIN_POT_SI 4

USB Usb;
//USBHub Hub(&Usb);
HIDUniversal Hid(&Usb);
JoystickEventHandler JoyEventHandler;
JoystickReportParser Joy(&JoyEventHandler);

uint8_t lastAxes[HID_JOYSTICK_NUM_AXIS];
uint16_t heldButtons;
bool hasJoystickPosition;

void init_usb_host() {
  if (Usb.Init() == -1) {
    LOG_LINE(F("USB Host Error!"));
    while (Usb.Init() == -1) {
      LED_ON();
      delay(100);
      LOG('.');
      LED_OFF();
      delay(100);
    }
  }

  if (!Hid.SetReportParser(0, &Joy)) {
    LOG_LINE(F("SetReportParser!"));    
  }
}

//
//
//

void init_pot_spi() {
  digitalWrite(PIN_POT_CS, HIGH);
  pinMode(PIN_POT_CS, OUTPUT);
  digitalWrite(PIN_POT_SCK, LOW);
  pinMode(PIN_POT_SCK, OUTPUT);
  pinMode(PIN_POT_SI, OUTPUT);
  write_pot_axes();
}

void shift_pot_axis(uint8_t wiper) {
  shiftOut(PIN_POT_SI, PIN_POT_SCK, MSBFIRST, 0x13); // write both wipers
  shiftOut(PIN_POT_SI, PIN_POT_SCK, MSBFIRST, wiper);
}

void write_pot_axes() {
  const uint8_t x = hasJoystickPosition ? lastAxes[profile.mapping.xAxis] : profile.paddles.x.center.hid;
  const uint8_t y = hasJoystickPosition ? lastAxes[profile.mapping.yAxis] : profile.paddles.y.center.hid;
  digitalWrite(PIN_POT_CS, LOW);
  shift_pot_axis(profile.paddles.x.wiperFor(x)); // far chip, POT#2 -> PDL0
  shift_pot_axis(profile.paddles.y.wiperFor(y)); // near chip, POT#1 -> PDL1
  digitalWrite(PIN_POT_CS, HIGH);
}

//
//
//

void JoystickEventHandler::OnAxisChanged(const uint8_t *axis) {
  for (uint8_t i = 0; i < HID_JOYSTICK_NUM_AXIS; i++) {
    lastAxes[i] = axis[i];
    LOG(i);
    LOG('=');
    LOG_HEX(axis[i]);
    if (i == profile.mapping.xAxis) LOG(F("-> X"));
    if (i == profile.mapping.yAxis) LOG(F("-> Y"));
    LOG(F(","));
  }
  LOG_LINE();

  hasJoystickPosition = true;
  write_pot_axes();
}

void JoystickEventHandler::OnHatSwitch(uint8_t hat) {
  LOG(F("Hat: "));
  LOG_HEX(hat);
  LOG_LINE();
}

void write_buttons() {
  digitalWrite(PIN_A2_BTN0, (heldButtons >> profile.mapping.button0) & 1);
  digitalWrite(PIN_A2_BTN1, (heldButtons >> profile.mapping.button1) & 1);
}

void log_button(uint8_t id) {
  LOG(id);
  if (id == profile.mapping.button0) LOG(F("-> BTN0"));
  if (id == profile.mapping.button1) LOG(F("-> BTN1"));
  LOG_LINE();
}

void JoystickEventHandler::OnButtonUp(uint8_t but_id) {
  heldButtons &= ~(1U << but_id);
  write_buttons();
  LOG(F("Up: "));
  log_button(but_id);
}

void JoystickEventHandler::OnButtonDn(uint8_t but_id) {
  heldButtons |= 1U << but_id;
  write_buttons();
  LOG(F("Dn: "));
  log_button(but_id);
}

//
//
//

void setup() {
  pinMode(PIN_A2_BTN0, OUTPUT);
  pinMode(PIN_A2_BTN1, OUTPUT);
  pinMode(PIN_A2_BTN2, OUTPUT);
  pinMode(PIN_A2_BTN3, OUTPUT);
  pinMode(PIN_A2_ANN0, INPUT);
  pinMode(PIN_A2_ANN1, INPUT);
  pinMode(PIN_A2_ANN2, INPUT);
  pinMode(PIN_A2_ANN3, INPUT);
  pinMode(PIN_A2_STROBE, INPUT);

  digitalWrite(PIN_A2_BTN0, LOW);
  digitalWrite(PIN_A2_BTN1, LOW);
  digitalWrite(PIN_A2_BTN2, LOW);
  digitalWrite(PIN_A2_BTN3, LOW);

  Serial.begin(115200);
  beginCalibration();
  LED_INIT();

  init_usb_host();

  init_pot_spi();

  LOG_LINE(F("HELLO!"));
}

void loop() {
  Usb.Task();
  if (pollCalibration()) {
    write_pot_axes();
    write_buttons();
  }
  /*if (!digitalRead(PIN_A2_STROBE)) {
    LOG_HEX(digitalRead(PIN_A2_ANN0));
    LOG_HEX(digitalRead(PIN_A2_ANN1));
    LOG_HEX(digitalRead(PIN_A2_ANN2));
    LOG_HEX(digitalRead(PIN_A2_ANN3));
    LOG_LINE("STROBE");
  }*/
}
