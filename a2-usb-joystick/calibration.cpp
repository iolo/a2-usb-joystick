#include <Arduino.h>
#include <EEPROM.h>
#include <string.h>
#include "calibration.h"
#include "hidjoystickrptparser.h"

static const JoystickProfile defaults = {
  {{{0, 255}, {127, 170}, {255, 71}}, {{0, 255}, {127, 173}, {255, 71}}},
  {3, 2, 2, 3}
};

JoystickProfile profile = defaults;

namespace {
struct ProfileHeader {
  char magic[4];
  uint8_t version;
  uint8_t activeCopy;
};

const char profileMagic[4] = {'A', '2', 'J', 'S'};
const uint8_t profileVersion = 1; // Bump when the stored profile layout changes.

bool readHeader(ProfileHeader &header) {
  EEPROM.get(0, header);
  return memcmp(header.magic, profileMagic, sizeof(profileMagic)) == 0 &&
         header.version == profileVersion && header.activeCopy < 2;
}

int profileAddress(uint8_t copy) {
  return sizeof(ProfileHeader) + copy * sizeof(JoystickProfile);
}

bool validAxis(const AxisCalibration &axis) {
  return axis.low.hid < axis.center.hid && axis.center.hid < axis.high.hid &&
         axis.low.wiper > axis.center.wiper && axis.center.wiper > axis.high.wiper;
}

bool validMapping(const ControlMapping &m) {
  return m.xAxis < HID_JOYSTICK_NUM_AXIS && m.yAxis < HID_JOYSTICK_NUM_AXIS &&
         m.button0 < HID_JOYSTICK_NUM_BTNS && m.button1 < HID_JOYSTICK_NUM_BTNS;
}

bool loadProfile() {
  ProfileHeader header;
  if (!readHeader(header)) return false;
  JoystickProfile saved;
  EEPROM.get(profileAddress(header.activeCopy), saved);
  if (!validAxis(saved.paddles.x) || !validAxis(saved.paddles.y) ||
      !validMapping(saved.mapping)) return false;
  profile = saved;
  return true;
}

void saveProfile() {
  ProfileHeader header;
  const uint8_t copy = readHeader(header) ? header.activeCopy ^ 1 : 0;
  EEPROM.put(profileAddress(copy), profile);
  memcpy(header.magic, profileMagic, sizeof(profileMagic));
  header.version = profileVersion;
  header.activeCopy = copy;
  EEPROM.put(0, header); // Commit after the profile data is complete.
}

bool readByte(char *s, uint8_t &value) {
  if (!s || !*s || *s == '-' || *s == '+') return false;
  char *end;
  bool hex = s[0] == '0' && (s[1] == 'x' || s[1] == 'X');
  unsigned long n = strtoul(s, &end, hex ? 16 : 10);
  if (*end || n > 255) return false;
  value = n;
  return true;
}

char *nextToken() {
  return strtok(NULL, " \t");
}

bool readPoint(CalibrationPoint &point) {
  return readByte(nextToken(), point.hid) && readByte(nextToken(), point.wiper);
}

void printPoint(const CalibrationPoint &point) {
  Serial.print(' ');
  Serial.print(point.hid);
  Serial.print(' ');
  Serial.print(point.wiper);
}

void printAxis(char name, const AxisCalibration &axis) {
  Serial.print(name);
  printPoint(axis.low);
  printPoint(axis.center);
  printPoint(axis.high);
  Serial.println();
}

void printMapping() {
  Serial.print(F("map "));
  Serial.print(profile.mapping.xAxis);
  Serial.print(' ');
  Serial.print(profile.mapping.yAxis);
  Serial.print(' ');
  Serial.print(profile.mapping.button0);
  Serial.print(' ');
  Serial.println(profile.mapping.button1);
}

void help() {
  Serial.println(F("show | x/y hidLow wiperLow hidCenter wiperCenter hidHigh wiperHigh | map xAxis yAxis btn0 btn1 | save | load | defaults"));
}

bool command(char *line) {
  char *cmd = strtok(line, " \t");
  if (!cmd) return false;
  if (!strcmp(cmd, "x") || !strcmp(cmd, "y")) {
    AxisCalibration axis;
    if (!readPoint(axis.low) || !readPoint(axis.center) || !readPoint(axis.high)) {
      help();
      return false;
    }
    if (nextToken() || !validAxis(axis)) {
      Serial.println(F("Use increasing HID values and decreasing wiper codes (0..255)."));
      return false;
    }
    (*cmd == 'x' ? profile.paddles.x : profile.paddles.y) = axis;
    printAxis(*cmd, axis);
    return true;
  }
  if (!strcmp(cmd, "map")) {
    ControlMapping m;
    if (!readByte(nextToken(), m.xAxis) || !readByte(nextToken(), m.yAxis) ||
        !readByte(nextToken(), m.button0) || !readByte(nextToken(), m.button1) ||
        nextToken() || !validMapping(m)) {
      Serial.println(F("Use map X Y BTN0 BTN1, axes 0..4 and buttons 0..11."));
      return false;
    }
    profile.mapping = m;
    printMapping();
    return true;
  }
  if (nextToken()) { help(); return false; }
  if (!strcmp(cmd, "save")) {
    saveProfile();
    Serial.println(F("Saved profile."));
  } else if (!strcmp(cmd, "load")) {
    if (!loadProfile()) {
      Serial.println(F("No saved profile."));
      return false;
    }
    Serial.println(F("Loaded profile."));
    return true;
  } else if (!strcmp(cmd, "show")) {
    printMapping();
    printAxis('x', profile.paddles.x);
    printAxis('y', profile.paddles.y);
  } else if (!strcmp(cmd, "defaults")) {
    profile = defaults;
    Serial.println(F("Defaults applied. Use save to keep them."));
    return true;
  } else {
    help();
  }
  return false;
}
} // namespace

void beginCalibration() {
  loadProfile();
  Serial.println(F("Joystick calibration: type help and press Enter."));
}

bool pollCalibration() {
  static char line[64];
  static uint8_t length;
  static bool overflow;
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\r' || c == '\n') {
      line[length] = '\0';
      bool run = !overflow && length;
      if (overflow) Serial.println(F("Command too long."));
      length = 0;
      overflow = false;
      return run && command(line);
    }
    if (length < sizeof(line) - 1) line[length++] = c;
    else overflow = true;
  }
  return false;
}
