#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include "AudioTools.h"
#include <audio.h>
#include <screen.h>
#include <buttons.h>
#include <clock.h>

// SD Pins
#define SDSPI_MISO 19
#define SDSPI_MOSI 13
#define SDSPI_SCK 14
#define SDSPI_CS 5

// Button pins
#define ADD_PIN 27
#define SUB_PIN 17

// State manager
int btnState;
int btnState2;

int lastBtnState = HIGH;
int lastBtnState2 = HIGH;

void setup()
{
    Serial.begin(115200);
    AudioLogger::instance().begin(Serial, AudioLogger::Info);

    pinMode(21, OUTPUT);
    digitalWrite(21, HIGH);

    SPI.begin(SDSPI_SCK, SDSPI_MISO, SDSPI_MOSI, SDSPI_CS);

    if (!SD.begin(SDSPI_CS))
    {
        Serial.println("Card Mount Failed");
        return;
    }
    Serial.println("SD Card Initialized successfully!");
    Serial.println("Checking PSRAM...");

    if (psramFound())
    {
        Serial.println("PSRAM detected!");
        Serial.printf("PSRAM size: %u bytes\n", ESP.getPsramSize());
    }
    else
    {
        Serial.println("No PSRAM detected.");
    }

    if(!buttons_init())
        return;
    if (!clock_init())
        return;
    if (!screen_init())
        return;
    if (!audio_init())
        return;
    Serial.println("Yes");
    // audio_play("/audio/test.wav");
}

void loop()
{
    buttons_update();

    audio_update();

    if (!audio_playing())
    {
        screen_update();
    }

    delay(5);
}