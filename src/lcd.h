//
// Created by zhi on 25-12-26.
//

#ifndef LCD_H
#define LCD_H

#pragma once

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <Adafruit_ST7789.h>
#include <SPI.h>
#include <data.h>

#define TFT_CS        32
#define TFT_RST       33
#define TFT_DC        27
#define TFT_BACKLIGHT 12
#define WIDTH         160
#define HEIGHT        128

void initLCD();

extern Adafruit_ST7735 tft;

void DrawFont(Adafruit_ST7735& tft, const FONT16 data[], int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color, uint16_t bg, const char *s);


#endif //LCD_H
