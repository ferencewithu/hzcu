// Created by zhi on 25-12-26.
//

#include "lcd.h"

Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

void initLCD() {
    tft.initR(INITR_BLACKTAB);
    tft.setRotation(3);
    tft.fillScreen(ST77XX_BLACK);
    pinMode(TFT_BACKLIGHT, OUTPUT);
    digitalWrite(TFT_BACKLIGHT, HIGH);
}

void DrawFont(Adafruit_ST7735 &tft, const FONT16 data[], int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color,
              uint16_t bg, const char *s) {
    uint16_t k;
    while (*s) {
        for (k = 0; data[k].Index[0] != 0 || data[k].Index[1] != 0 || data[k].Index[2] != 0; k++) {
            if ((data[k].Index[0] == (uint8_t) s[0]) && (data[k].Index[1] == (uint8_t) s[1]) && (
                    data[k].Index[2] == (uint8_t) s[2])) {
                if (x + w > WIDTH) {
                    x = 0;
                    y = y + h;
                }
                if (y + h > HEIGHT) {
                    x = 0;
                    y = 0;
                }
                tft.drawBitmap(x, y, data[k].Msk, w, h, color, bg);
                x += w;
                break;
            }
        }
        s += 3;
    }
}
