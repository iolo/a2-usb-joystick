#include "hidjoystickrptparser.h"

JoystickReportParser::JoystickReportParser(JoystickEventHandler *eventHandler) :
eventHandler(eventHandler),
oldHat(0xDE),
oldButtons(0) {
        memset(oldAxis, 0, sizeof(oldAxis));
}

void JoystickReportParser::Parse(USBHID *hid, bool is_rpt_id, uint8_t len, uint8_t *buf) {
        if (len < 7) return;

        // Checking if there are changes in report since the method was last called
        // Calling Game Pad event handler
        if (eventHandler && (oldHat == 0xDE || memcmp(oldAxis, buf, sizeof(oldAxis)))) {
                eventHandler->OnAxisChanged(buf);
                memcpy(oldAxis, buf, sizeof(oldAxis));
        }

        uint8_t hat = (buf[5] & 0xF);

        // Calling Hat Switch event handler
        if (hat != oldHat && eventHandler) {
                eventHandler->OnHatSwitch(hat);
                oldHat = hat;
        }

        uint16_t buttons = (0x0000 | buf[6]);
        buttons <<= 4;
        buttons |= (buf[5] >> 4);
        uint16_t changes = (buttons ^ oldButtons);

        // Calling Button Event Handler for every button changed
        if (changes) {
                for (uint8_t i = 0; i < 0x0C; i++) {
                        uint16_t mask = (0x0001 << i);

                        if (((mask & changes) > 0) && eventHandler) {
                                if ((buttons & mask) > 0)
                                        eventHandler->OnButtonDn(i);
                                else
                                        eventHandler->OnButtonUp(i);
                        }
                }
                oldButtons = buttons;
        }
}
