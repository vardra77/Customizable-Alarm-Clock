#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
#include <SD.h>
#include <TJpg_Decoder.h>
#include <icons.h>
#include <clock.h>

// Pins
#define TFT_SDA 23
#define TFT_SCL 18
#define TFT_CS 15
#define TFT_DC 2
#define TFT_RST 4

Adafruit_ST7735 *tft = nullptr;

String current = "";

bool tft_output(int16_t x, int16_t y, uint16_t w, uint16_t h, uint16_t *bitmap)
{
    if (x >= tft->width() || y >= tft->height())
        return 0;

    tft->drawRGBBitmap(x, y, bitmap, w, h);

    return 1;
}

void drawTransparentIcon(
    int16_t x,
    int16_t y,
    const uint16_t *bitmap,
    uint16_t w,
    uint16_t h)
{
    for (uint16_t py = 0; py < h; py++)
    {
        for (uint16_t px = 0; px < w; px++)
        {

            uint16_t color = pgm_read_word(
                &bitmap[py * w + px]);

            if (color != 0x0000)
            {
                tft->drawPixel(x + px, y + py, color);
            }
        }
    }
}

void drawClock() {
  bool editing = clock_adjusting();

  String clockText = clock_getFormat();
  String amPmText = clock_getSuffix();

  tft->setTextWrap(false);
  tft->setTextColor(editing ? ST7735_YELLOW : ST7735_WHITE);

  tft->setTextSize(3);
  int16_t x1, y1;
  uint16_t textWidth, textHeight;
  tft->getTextBounds(clockText, 0, 0, &x1, &y1, &textWidth, &textHeight);

  int16_t x = (tft->width() - textWidth) / 2 - x1;
  int16_t y = (tft->height() - textHeight) / 2 - y1 - 6; 
  
  tft->setCursor(x, y);
  tft->print(clockText);

  tft->setTextSize(1);
  int16_t amX1, amY1;
  uint16_t amWidth, amHeight;
  tft->getTextBounds(amPmText, 0, 0, &amX1, &amY1, &amWidth, &amHeight);

  int16_t amX = (tft->width() - amWidth) / 2 - amX1;
  int16_t amY = y + textHeight + 6; 

  tft->setCursor(amX, amY);
  tft->print(amPmText);
}


void drawMain()
{
    TJpgDec.drawSdJpg(0, 0, "/images/test.jpg");

    // SD card icon.
    drawTransparentIcon(
        1, 1,
        icon_sdcard_el_heo5t0iec,
        16, 16);

    // Bottom-right LED icons.
    drawTransparentIcon(
        143, 111,
        icon_led_el_dqh18ld82,
        16, 16);

    drawTransparentIcon(
        127, 111,
        icon_led_el_ykbdwqhe6,
        16, 16);

    drawClock();
}

bool screen_init()
{
    tft = new Adafruit_ST7735(TFT_CS, TFT_DC, TFT_SDA, TFT_SCL, TFT_RST);

    tft->initR(INITR_18GREENTAB);
    tft->setRotation(1);

    TJpgDec.setCallback(tft_output);
    TJpgDec.setJpgScale(1);

    drawMain();

    return true;
}

bool screen_renderImage(String path)
{
    if (!path)
        return false;
    if (path == current)
        return false;
    current = path;

    return true;
}

String lastPath = current;
bool lastState = clock_adjusting();
void screen_update()
{
    if (lastPath != current || clock_passed() || lastState != clock_adjusting())
    {
        drawMain();
        lastPath = current;
        lastState = clock_adjusting();
    }
}