//
// Created by zhi on 25-12-27.
//

#ifndef TIMER_H
#define TIMER_H

#pragma once
#include <functional>
#include <thread>
#include <atomic>

class Timer {
public:
    Timer();
    ~Timer();

    void start(int periodMs, std::function<void()> callback);
    void pause();
    void resume();
    void stop();

private:
    std::thread worker;
    std::atomic<bool> running;
    std::atomic<bool> paused;
    int period;
    std::function<void()> cb;
};
#endif //TIMER_H
