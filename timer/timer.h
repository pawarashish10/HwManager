//
//  timer.hpp
//  HwManager
//
//  Created by Ashish Pawar on 9/21/25.
//
#pragma once
#ifndef timer_hpp
#define timer_hpp
#include <stdio.h>
#endif /* timer_hpp */

#include <thread>
#include <atomic>
#include <chrono>
#include <condition_variable>
#include <mutex>
#include <functional>

class timer {
private:
    std::thread worker_;
    std::atomic<bool> running_;
    int intervalSec_;
    bool active_;
    std::mutex mtx_;
    std::condition_variable cv_;
    std::function<void()> callback_;
    void run();

public:
    timer();
    ~timer();

    void start(int intervalSec, std::function<void()> callback);
    void reset(int newInterval);
    void stop();

    int getInterval();
    bool isRunning();
    bool isActive();
    void setActive(bool value);
};
