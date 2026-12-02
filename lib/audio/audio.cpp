#include <audio.h>
#include <Arduino.h>
#include <SD.h>
#include "AudioTools.h"
#include "AudioTools/AudioCodecs/CodecWAV.h" // WAV Decoder

// Pins
#define I2S_DOUT 22
#define I2S_LRC 25
#define I2S_BCLK 26

#define AUDIO_SAMPLE_RATE 44100

// Audio stream
I2SStream* i2s = nullptr;
VolumeStream* volume = nullptr;
EncodedAudioStream* dec = nullptr;
StreamCopy* copier = nullptr;

File audioFile;

// State vars
bool playing = false;

bool audio_play(String path)
{
    if (playing)
        return false;

    audioFile = SD.open(path, FILE_READ);
    if (!audioFile)
    {
        Serial.println("Could not open WAV file!");
        return false;
    }

    copier->begin(*dec, audioFile); // copier is a pointer
    playing = true;

    return true;
}

bool audio_stop()
{
    if (!playing || !audioFile)
        return false;

    audioFile.close();
    dec->end();
    volume->end();
    i2s->end();

    playing = false;

    return true;
}

bool audio_playing() {
    return playing;
}

bool audio_init()
{
    i2s = new I2SStream();
    volume = new VolumeStream(*i2s);
    dec = new EncodedAudioStream(volume, new WAVDecoder());
    copier = new StreamCopy(4096);
    
    // Configure the i2s driver
    auto config = i2s->defaultConfig(TX_MODE);
    config.sample_rate = AUDIO_SAMPLE_RATE;
    config.bits_per_sample = 16;
    config.channels = 2;
    config.pin_bck = I2S_BCLK;
    config.pin_ws = I2S_LRC;
    config.pin_data = I2S_DOUT;
    config.buffer_count = 12;
    config.buffer_size = 1024;
    config.is_master = true;

    i2s->begin(config);

    // Configure volume control
    auto vcfg = volume->defaultConfig();
    vcfg.copyFrom(config);
    volume->begin(vcfg);
    volume->setVolume(0.5);

    if(!dec->begin()) {
        Serial.println("Could not start decoder!");
        return false;
    }

    Serial.println("Audio init sucess!");

    return true;
}

void audio_update()
{
   if(!playing) return;
   if(!copier->copy()) {
    audio_stop();
   }
}