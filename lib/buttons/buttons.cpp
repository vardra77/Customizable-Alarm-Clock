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

String currentAdjust = "hr";
std::unordered_map<std::string, btn> buttons = {
    {"ADD", {27, false, false, LOW, []() {
        if(!clock_adjusting()) return;
        clock_adjustTime(1, currentAdjust);
    }, 0, 0, {}}},
    {"CLCK", {16, false, false, LOW, [](){
        if(!clock_adjusting()) return;
        if(currentAdjust == "hr") {
            currentAdjust = "min";
        } else {
            clock_setAdjusting(false);
        }
    }, 2000, 0, []() {
        if(clock_adjusting()) return;
        clock_setAdjusting(true);
        currentAdjust = "hr";
    }}},
     {"SUB", {17, false, false, LOW, []() {
        if(!clock_adjusting()) return;
        clock_adjustTime(-1, currentAdjust);
    }, 0, 0, {}}},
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