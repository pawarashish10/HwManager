//
//  timerManager.hpp
//  HwManager
//
//  Created by Ashish Pawar on 9/21/25.
//
#pragma once
#ifndef timerManager_hpp
#define timerManager_hpp

#include <stdio.h>

#endif /* timerManager_hpp */
#include <mutex>
#include "timer/timer.h"
#include "app/config.h"
#include "Logger/logger.h"

class timeManager{
private:
    std::mutex mtx_;
    std::array<timer,MAX_TIMERS> timers_;
public:
    timeManager(){};
    ~timeManager(){clearAll();};
    bool clearAll();
    bool addTimer(int intervalSec, std::function<void()> callback);
    bool resetTimer(int id, int newInterval);
    //bool removeTimer(int id);
    bool listTimers();
    int getInterval(int id);
    bool clearTimer(int id);
    
};
