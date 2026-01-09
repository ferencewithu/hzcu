//
// Created by zhi on 25-12-26.
// Snake.cpp
//

#include "Snake.h"

#include <Arduino.h>
#include <cstdlib>
#include <cstring>
#include <iostream>


Snake::Snake(const int startX, const int startY) {
    body.push_back(Point(startX, startY));
    dir = Point(1, 0); // 初始向右
}

Point Snake::nextHead() const {
    const Point head = body.front();
    return Point(head.x + dir.x, head.y + dir.y);
}

void Snake::move(const bool grow) {
    const Point newHead = nextHead();
    body.push_front(newHead);
    if (!grow) {
        Serial.println("not grow, pop back");
        body.pop_back();
    }
}

bool Snake::isSelfCollision(const Point &p) const {
    for (auto &seg: body) {
        if (p == seg) return true;
    }
    return false;
}

Background::Background() {
    width = BIT_WIDTH;
    height = BIT_HEIGHT;

    snake = new Snake(160/4/2, 128/4/2);

    for (int i = 0; i < width; i++) {
        walls.push_back(Point(i, 0));
        walls.push_back(Point(i, height - 1));
    }

    for (int j = 0; j < height; j++) {
        walls.push_back(Point(0, j));
        walls.push_back(Point(width - 1, j));
    }
}

void Background::generateFood() {
    while (1) {
        food.x = rand() % (width - 2) + 1;
        food.y = rand() % (height - 2) + 1;
        if (!snake->isSelfCollision(food)) break;
    }
}

bool Background::isWall(const Point &p) const {
    if (p.x == 0 || p.x == width - 1 || p.y == 0 || p.y == height - 1) {
        return true;
    }
    return false;
}

void Background::toBitmap() {
    clearBitmap();

    // 绘制墙壁
    for (auto &w: walls) {
        drawCell(w.x/2, w.y,  w.x%2);
    }

    // 绘制食物
    drawCell(food.x/2, food.y,  food.x%2);

    // 绘制蛇
    for (auto &seg: snake->body) {
        Serial.printf("x = %d y= %d", seg.x, seg.y);
        drawCell(seg.x/2, seg.y,  seg.x%2);
    }

}


void drawCell(int x, int y, int high) {
    for (int i = 0; i < 4; i++) {
        screenBitmap[(y*4+i)*20 + x] |= high ? 0x0f : 0xf0;
    }
}

void clearBitmap() {
    memset(screenBitmap, 0, sizeof(screenBitmap));
}

