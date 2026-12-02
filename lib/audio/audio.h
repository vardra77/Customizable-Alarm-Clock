#ifndef AUDIO_H
#define AUDIO_H

#include <Arduino.h>

bool audio_init();
void audio_update();
bool audio_play(String path);
bool audio_stop();
bool audio_playing();

#endif