#ifndef CLOCK_H
#define CLOCK_H

#include <Arduino.h>

bool clock_init();
bool clock_passed();
String clock_getFormat();
String clock_getSuffix();
struct tm* clock_getTime();
void clock_adjustTime(int dir, String toAdjust);
void clock_setAdjusting(bool state);
bool clock_adjusting();

#endif