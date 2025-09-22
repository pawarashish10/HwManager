//
//  logger.hpp
//  HwManager
//
//  Created by Ashish Pawar on 9/19/25.
//

#pragma once
#ifndef logger_hpp
#define logger_hpp
#endif /* logger_hpp */
#include<mutex>
#include <stdio.h>
#include <iostream>

enum class logLevel{
    INFO=0,
    DBUG=1,
    WARN=2,
    ERROR=3
};

class logger{
private:
    logger(){
        level_=logLevel::INFO;
    }
    std::mutex mtx_;
    logLevel level_;
public:
    static logger& instance();
    void setLevel(logLevel lvl);
    logLevel level();
    void log(logLevel lvl, const std::string & msg);
    
};

#define LOG_D(msg) logger::instance().log(logLevel::DBUG, (msg))
#define LOG_I(msg) logger::instance().log(logLevel::INFO, (msg))
#define LOG_W(msg) logger::instance().log(logLevel::WARN, (msg))
#define LOG_E(msg) logger::instance().log(logLevel::ERROR, (msg))

