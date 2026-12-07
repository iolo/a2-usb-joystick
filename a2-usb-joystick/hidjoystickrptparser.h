#if !defined(__HIDJOYSTICKRPTPARSER_H__)
#define __HIDJOYSTICKRPTPARSER_H__

#include <usbhid.h>

class JoystickEventHandler {
public:
        virtual void OnAxisChanged(const uint8_t *pad);
        virtual void OnHatSwitch(uint8_t hat);
        virtual void OnButtonUp(uint8_t but_id);
        virtual void OnButtonDn(uint8_t but_id);
};

#define HID_JOYSTICK_NUM_AXIS 5
#define HID_JOYSTICK_NUM_BTNS 12

class JoystickReportParser : public HIDReportParser {
        JoystickEventHandler *eventHandler;

        uint8_t oldAxis[HID_JOYSTICK_NUM_AXIS];
        uint8_t oldHat;
        uint16_t oldButtons;

public:
        JoystickReportParser(JoystickEventHandler *eventHandler);

        virtual void Parse(USBHID *hid, bool is_rpt_id, uint8_t len, uint8_t *buf);
};

#endif // __HIDJOYSTICKRPTPARSER_H__
