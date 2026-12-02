#ifndef SCREEN_H
#define SCREEN_H

#include <Arduino.h>

bool screen_init();
bool screen_renderImage(String path);
void screen_update();

#endif