#pragma once
#include <deque>
#include <vector>
#include <cstdint>


static const int BIT_SIZE = 4;      // 每个单位占 4×4 像素
static const int BIT_WIDTH = 40;    // 160 / 4
static const int BIT_HEIGHT = 32;   // 128 / 4

// 位图：20 字节 × 128 行 = 2560 字节
extern uint8_t screenBitmap[20 * 128];

struct Point {
    int x, y;
    Point(int x=0, int y=0) : x(x), y(y) {}
    bool operator==(const Point& o) const { return x == o.x && y == o.y; }
};

class Snake {
public:
    std::deque<Point> body;
    Point dir;

    Snake(int startX, int startY);
    Point nextHead() const;
    void move(bool grow);
    bool isSelfCollision(const Point& p) const;
};

class Background {
public:
    int width, height;
    std::vector<Point> walls;
    Snake *snake;
    Point food;


    Background();
    void generateFood();
    bool isWall(const Point& p) const;

    void toBitmap();
};

void clearBitmap();
void drawCell(int x, int y, int high);