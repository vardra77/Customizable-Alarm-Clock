#include <Arduino.h>
#include <buttons.h>
#include <clock.h>
#include <unordered_map>

struct btn
{
    int pin;
    bool isPressed;
    bool wasHeld;
    int lastState;
    std::function<void()> onPress;
    int holdDur;
    uint32_t lastHold;
    std::function<void()> onHold;
};

std::unordered_map<std::string, btn> buttons = {
    {"ADD", {27, false, false, LOW, []() {
        clock_adjustTime(1, "hr");
    }, 0, 0, {}}},
    {"SUB", {17, false, false, LOW, {}, 2000, 0, []() {
        clock_adjustTime(1, "min");
    }}}
};

bool buttons_init()
{
    for (const auto &[index, info] : buttons)
    {
        pinMode(info.pin, INPUT_PULLUP);
    }
    return true;
}

bool buttons_pressed(const std::string& name)
{
    auto info = buttons.find(name);
    if(info == buttons.end()) return false;
    return info->second.isPressed;
}

void buttons_update()
{
    for (auto &[index, info] : buttons)
    {
        int state = digitalRead(info.pin);
        if (state != info.lastState)
        {
            if (state == LOW)
            {
                info.lastHold = millis();
                info.isPressed = true;
                
                if(info.onPress) {
                    info.onPress();
                }
            }
            else
            {
                info.wasHeld = false;
                info.isPressed = false;
            }
            info.lastState = state;
        }
        if(info.holdDur > 0 && info.isPressed && !info.wasHeld) {
            if((millis() - info.lastHold) >= info.holdDur) {
                info.wasHeld = true;
                if(info.onHold) {
                    info.onHold();
                }
            }
        }
    }
}