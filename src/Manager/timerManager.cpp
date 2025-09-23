//
//  timerManager.cpp
//  HwManager
//
//  Created by Ashish Pawar on 9/21/25.
//

#include "Manager/timerManager.h"

bool timeManager::addTimer(int intervalSec, std::function<void()> callback){
    std::lock_guard<std::mutex> lock(mtx_);
    for(int i=0; i < MAX_TIMERS; i++){
        if(!timers_[i].isActive()){
            timers_[i].start(intervalSec, callback);
            LOG_I("Added timer " + std::to_string(i+1) + " of " +std::to_string(intervalSec) + "s");
            return true;
        }
    }
    LOG_E("All timers are already in use - clear one to add another");
    return false;
}

bool timeManager::resetTimer(int id, int newInterval){
    std::lock_guard<std::mutex> lock(mtx_);
    if(id > MAX_TIMERS || id < 1){
        LOG_E("Please enter correct timer id");
        return false;
    }
    if(!timers_[id - 1].isActive()){
        LOG_E("Entered timer is not active now");
        return false;
    }
    timers_[id-1].reset(newInterval);
    LOG_I("succesfully resetted Timer" + std::to_string(id));
    return true;
}

bool timeManager::clearTimer(int id){
    std::lock_guard<std::mutex> lock(mtx_);
    if(id > MAX_TIMERS || id < 1){
        LOG_E("Please enter correct timer id");
        return false;
    }
    if(!timers_[id - 1].isActive()){
        LOG_E("Entered timer is not active now");
        return false;
    }
    timers_[id-1].stop();
    LOG_I("succesfully removed Timer " + std::to_string(id));
    return true;
}

/*bool timeManager::clearTimer(int id){
    std::lock_guard<std::mutex> lock(mtx_);
    if(timers_[id].isActive()){
        timers_[id].stop();
    }
    
    LOG_I("timer"+std::to_string(id) + "is cleared");
    return true;
}*/

int timeManager::getInterval(int id){
    std::lock_guard<std::mutex> lock(mtx_);
    if (id < 1 || id > ::MAX_TIMERS) {
        LOG_E("Please enter correct timer id");
        return -1;
    }
    if (!timers_[id-1].isActive()) {
        LOG_E("Entered timer is not active now");
        return -1;
    }
    return timers_[id-1].getInterval();
}

bool timeManager::clearAll(){
    std::lock_guard<std::mutex> lock(mtx_);
    for(int i = 0; i < MAX_TIMERS; i ++){
        if(timers_[i].isActive()){
            timers_[i].stop();
        }
    }
    LOG_I("All timers are cleared");
    return true;
}

bool timeManager::listTimers() {
    std::lock_guard<std::mutex> lock(mtx_);

    std::cout << "Listing timers:" << std::endl;
    for (int i = 0; i < MAX_TIMERS; ++i) {
        if (timers_[i].getInterval() > 0 && timers_[i].isActive()) {
            std::cout << "Timer " << (i + 1)
                      << " -> interval: " << timers_[i].getInterval()
                      << " sec" << std::endl;
        } else {
            std::cout << "Timer " << (i + 1)
                      << " -> not active" << std::endl;
        }
    }
    return true;
}
