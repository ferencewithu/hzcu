//
// Created by zhi on 26-1-3.
//

#include "btn.h"

bool gameStarted  = false;
bool leftPressed  = false;
bool rightPressed = false;
bool upPressed    = false;
bool downPressed  = false;

void IRAM_ATTR btn1Interrupt() {
    // Handle button 1 press
    // left && game start
    if (!gameStarted) {
        gameStarted = true;
    } else {
        leftPressed = true;
    }

}

void IRAM_ATTR btn2Interrupt() {
    // Handle button 2 press
    // right
    rightPressed = true;
}

void IRAM_ATTR btn3Interrupt() {
    // Handle button 3 press
    // up
    upPressed = true;
}

void IRAM_ATTR btn4Interrupt() {
    // Handle button 4 press
    // down
    downPressed = true;
}

void initBtns() {
    pinMode(BTN_PIN1, INPUT_PULLUP);
    pinMode(BTN_PIN2, INPUT_PULLUP);
    pinMode(BTN_PIN3, INPUT_PULLUP);
    pinMode(BTN_PIN4, INPUT_PULLUP);

    attachInterrupt(digitalPinToInterrupt(BTN_PIN1), btn1Interrupt, FALLING);
    attachInterrupt(digitalPinToInterrupt(BTN_PIN2), btn2Interrupt, FALLING);
    attachInterrupt(digitalPinToInterrupt(BTN_PIN3), btn3Interrupt, FALLING);
    attachInterrupt(digitalPinToInterrupt(BTN_PIN4), btn4Interrupt, FALLING);
}
