//
// Created by zhi on 25-12-27.
// timer.cpp
//

#include "timer.h"
#include <chrono>

Timer::Timer() : running(false), paused(false), period(0) {}

Timer::~Timer() {
    stop();
}

void Timer::start(int periodMs, std::function<void()> callback) {
    if (running) return;

    period = periodMs;
    cb = callback;
    running = true;
    paused = false;

    worker = std::thread([this]() {
        while (running) {

            if (!paused) {
                cb();  // 调用回调函数
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(period));
        }
    });
}

void Timer::pause() {
    paused = true;
}

void Timer::resume() {
    paused = false;
}

void Timer::stop() {
    if (!running) return;
    running = false;
    if (worker.joinable())
        worker.join();
}
