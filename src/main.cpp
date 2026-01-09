// main.cpp

#include "Arduino.h"
#include "btn.h"
#include "data.h"
#include "Snake.h"
#include "lcd.h"
#include "timer.h"

uint8_t screenBitmap[20 * 128];

extern const FONT16 beginStr[];

enum GameState {
    STATE_START, // 开始界面
    STATE_PLAYING, // 游戏中
    STATE_GAMEOVER // 游戏结束
};

Background *bg = new Background();
GameState gameState = STATE_START;
Timer gameTimer, audioTimer;

void gameStep();
void gameAudioPlay();

void setup() {
    initLCD();
    initBtns();

    Serial.begin(115200);

    DrawFont(tft, beginStr, 0, 0, 16, 16, ST77XX_WHITE, ST77XX_BLUE, "按下按钮开始游戏");
    while (!gameStarted) {
        Serial.println("1");
    }
    tft.fillScreen(ST77XX_BLACK);
    DrawFont(tft, beginStr, 0, 0, 16, 16, ST77XX_WHITE, ST77XX_BLUE, "按下按钮开始游戏");

    gameTimer.start(500, gameStep);
    audioTimer.start(1000, gameAudioPlay);


    while (!gameStarted) { Serial.println("1"); }
}

void loop() {
    switch (gameState) {
        case STATE_START:
            tft.fillScreen(ST77XX_BLACK);

            bg->snake = new Snake(160/4/2, 128/4/2);
            bg->generateFood();

            bg->toBitmap();
            tft.drawBitmap(0, 0, screenBitmap, WIDTH, HEIGHT, ST77XX_WHITE);

            gameState = STATE_PLAYING;
            break;

        case STATE_PLAYING:
            break;

        case STATE_GAMEOVER:
            gameStarted = false;
            tft.fillScreen(ST77XX_BLACK);
            tft.drawBitmap(0, 0, screenBitmap, WIDTH, HEIGHT, ST77XX_WHITE);
            tft.fillScreen(ST77XX_BLACK);
            tft.drawBitmap(0, 0, screenBitmap, WIDTH, HEIGHT, ST77XX_WHITE);
            tft.fillScreen(ST77XX_BLACK);

            DrawFont(tft, endStr, 0, 0, 16, 16, ST77XX_WHITE, ST77XX_BLUE, "游戏结束！按下按钮重新开始");
            while (!gameStarted) {
                Serial.println("1");
            }
            gameState = STATE_START;
            break;
    }
}


void gameStep() {
    if (gameState != STATE_PLAYING) return;

    // 方向控制（使用你的按钮变量）
    if (upPressed) {
        bg->snake->dir = Point(0, -1);
        Serial.println("up");
        upPressed = false;
    }
    if (downPressed) {
        bg->snake->dir = Point(0, 1);
        Serial.println("down");
        downPressed = false;
    }
    if (leftPressed) {
        bg->snake->dir = Point(-1, 0);
        Serial.println("left");
        leftPressed = false;
    }
    if (rightPressed) {
        bg->snake->dir = Point(1, 0);
        Serial.println("right");
        rightPressed = false;
    }

    Point next = bg->snake->nextHead();

    // 撞墙或撞自己 → GameOver
    if (bg->isWall(next) || bg->snake->isSelfCollision(next)) {
        Serial.printf("x = %d y= %d", next.x, next.y);
        gameState = STATE_GAMEOVER;
        return;
    }

    // 吃食物
    if (next == bg->food) {
        Serial.println("eat food");
        bg->snake->move(true);
        bg->generateFood();
    } else {
        Serial.println("not eat food");
        bg->snake->move(false);
    }

    // 生成游戏画面
    tft.fillScreen(ST77XX_BLACK);
    bg->toBitmap();
    tft.drawBitmap(0, 0, screenBitmap, WIDTH, HEIGHT, ST77XX_WHITE);
}

void gameAudioPlay() {
    if (gameState != STATE_PLAYING) return;
    for (auto i : playingAudio) {
        dacWrite(25, i>>2);
        // delayMicroseconds((uint32_t)1000000/44100); // 控制采样间隔，保持音频节奏
    }
}