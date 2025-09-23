//
//  logger.cpp
//  HwManager
//
//  Created by Ashish Pawar on 9/19/25.
//

#include "Logger/logger.h"

logger & logger::instance(){
    static logger g;
    return g;
}
void logger::setLevel(logLevel lvl){
    std::lock_guard<std::mutex> lock(mtx_);
    level_ = lvl;
}

logLevel logger::level(){
    std::lock_guard<std::mutex> lock(mtx_);
    return level_;
}

void logger::log(logLevel lvl, const std::string &msg){
    std::lock_guard<std::mutex> lock(mtx_);
    
    switch(level_){
        case logLevel::INFO:
            if(lvl != logLevel::INFO && lvl != logLevel::ERROR) return;
            break;
        case logLevel::DBUG:
            break;
        case logLevel::WARN:
            if(lvl != logLevel::WARN && lvl != logLevel::ERROR) return;
            break;
        case logLevel::ERROR:
            if(lvl != logLevel::ERROR) return;
            break;
    }
    
    switch (lvl) {
        case logLevel::INFO:
            std::cout << "[INFO] ";
            break;
        case logLevel::DBUG:
            std::cout << "[DEBUG] ";
            break;
        case logLevel::WARN:
            std::cout << "[WARNING] ";
            break;
        case logLevel::ERROR:
            std::cout << "[ERROR] ";
            break;
    }
    std::cout << msg << std::endl;
}

