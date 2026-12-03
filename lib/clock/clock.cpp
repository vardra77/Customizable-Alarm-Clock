#include <clock.h>
#include <Arduino.h>

const uint32_t clockInterval = 60000;
uint32_t lastClock = 0;
bool updated = false;
bool adjusting = false;

bool clock_init()
{
    struct tm tm_init = {};
    tm_init.tm_year = 2026 - 1900; // Year since 1900
    tm_init.tm_mon = 10;           // 0-11 (November)
    tm_init.tm_mday = 5;
    tm_init.tm_hour = 12; // Start at 12 hours
    tm_init.tm_min = 0;   // Start at 0 minutes
    tm_init.tm_sec = 0;

    time_t t = mktime(&tm_init);

    struct timeval tv = {
        .tv_sec = t,
        .tv_usec = 0};
    settimeofday(&tv, nullptr);

    return true;
}

void clock_setAdjusting(bool state) {
    if(adjusting == state) return;
    adjusting = state;
}

bool clock_adjusting() {
    return adjusting;
}

void clock_adjustTime(int dir, String toAdjust) {
    if(!adjusting) return;

    struct tm* timeinfo = clock_getTime();
    if(!timeinfo) return;

    struct tm tm_new = *timeinfo;
    if(toAdjust == "min") {
        tm_new.tm_min += dir;
    } else if (toAdjust == "hr") {
        tm_new.tm_hour += dir;
    } else {
        return;
    }

    tm_new.tm_sec = 0;
    lastClock = millis();

    time_t t = mktime(&tm_new);

    struct timeval tv = {
        .tv_sec = t,
        .tv_usec = 0};
    settimeofday(&tv, nullptr);

    updated = true;
}

struct tm* clock_getTime()
{
    time_t now;
    time(&now);

    struct tm* timeinfo = localtime(&now);
    if (!timeinfo)
        return nullptr;
    return timeinfo;
}

bool clock_passed() {
    if(updated) {
        updated = false;
        return true;
    }
    uint32_t current = millis();
    bool passed = (current - lastClock >= clockInterval);
    if(passed) {
        lastClock = current;
    }
    return passed;
}

String clock_getFormat() {
    struct tm *timeinfo = clock_getTime();
    if (!timeinfo)
        return "ERROR";
    char clockText[6];
    int hour = timeinfo->tm_hour;
    if(hour > 12) {
        hour -= 12;
    } else if (hour == 0) {
        hour = 12;
    }
    snprintf(
        clockText,
        sizeof(clockText),
        "%02d:%02d",
        hour,
        timeinfo->tm_min
    );
    return String(clockText);
}

String clock_getSuffix() {
    struct tm *timeinfo = clock_getTime();
    if (!timeinfo)
        return "ERROR";
    if(timeinfo->tm_hour > 12) {
        return "P.M.";
    } else {
        return "A.M.";
    }
}