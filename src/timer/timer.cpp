//
//  timer.cpp
//  HwManager
//
//  Created by Ashish Pawar on 9/21/25.
//

#include "timer/timer.h"

timer::timer() : running_(false), intervalSec_(0), active_(false) {}

timer::~timer() {
    stop();
}

void timer::start(int intervalSec, std::function<void()> callback) {
    stop();
    intervalSec_ = intervalSec;
    callback_ = callback;
    running_ = true;
    active_ = true;
    worker_ = std::thread(&timer::run, this);
}

void timer::run() {
    std::unique_lock<std::mutex> lock(mtx_);
    while (running_) {
        if (cv_.wait_for(lock, std::chrono::seconds(intervalSec_)) == std::cv_status::timeout) {
            if (running_ && callback_) {
                callback_();
            }
        }
    }
}


void timer::reset(int newInterval) {
    {
        std::lock_guard<std::mutex> lock(mtx_);
        intervalSec_ = newInterval;
    }
    cv_.notify_one(); // wake up immediately with new interval
}

void timer::stop() {
    running_ = false;
    cv_.notify_one(); // wake thread so it can exit
    if (worker_.joinable()) worker_.join();
    active_ = false;
}

int timer::getInterval(){
    return intervalSec_;
}

bool timer::isRunning(){
    return running_;
}

bool timer::isActive(){
    return running_;
}

void timer::setActive(bool value){
    active_= value;
}
