//
//  app.hpp
//  HwManager
//
//  Created by Ashish Pawar on 9/20/25.
//

#pragma once
#ifndef app_hpp
#define app_hpp
#include <stdio.h>
#endif /* app_hpp */
#include "cmdParser/cmdParser.h"
#include "Manager/chipManager.h"
#include "hardware/hardware.h"
#include "Manager/timerManager.h"

class app{
private:
    cmdParser parser_;
    chipManager chipMgr_;
    timeManager timeMgr_;
    hardware hwr_;
public:
    explicit app(const std::string& hwPath = "");
    void run();
    bool handleChip(std::vector<std::string> cmd);
    bool handleApply(std::vector<std::string> cmd);
    bool handleTimer(std::vector<std::string> cmd);
    bool handleHelp(std::vector<std::string> cmd); 
};
