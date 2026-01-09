//
// Created by zhi on 25-12-26.
//

#ifndef BTN_H
#define BTN_H
#pragma once
#include <Arduino.h>

#define BTN_PIN1 0
#define BTN_PIN2 35
#define BTN_PIN3 34
#define BTN_PIN4 39

extern bool gameStarted;
extern bool leftPressed;
extern bool rightPressed;
extern bool upPressed;
extern bool downPressed;

void IRAM_ATTR btn1Interrupt();
void IRAM_ATTR btn2Interrupt();
void IRAM_ATTR btn3Interrupt();
void IRAM_ATTR btn4Interrupt();

void initBtns();

#endif //BTN_H
