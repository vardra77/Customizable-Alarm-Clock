#ifndef BUTTONS_H
#define BUTTONS_H

#include <Arduino.h>
#include <unordered_map>

bool buttons_init();
bool buttons_pressed(const std::string& name);
void buttons_update();

#endif