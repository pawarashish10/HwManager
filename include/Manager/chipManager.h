//
//  chipManager.hpp
//  HwManager
//
//  Created by Ashish Pawar on 9/20/25.
//
#pragma once
#ifndef chipManager_hpp
#define chipManager_hpp
#include <stdio.h>
#endif /* chipManager_hpp */
#include "chip/chip.h"
#include <mutex>
#include <array>
#include "Logger/logger.h"
class chipManager{
private:
    std::mutex mtx_;
    std::array<chip,3> chip_;
    bool applied_;
    bool dirty_;
    
public:
    chipManager();
    bool configureChip(int id, std::string desc, std::string ver, int mem);
    bool showChip(int chip_id);
    bool valid_id(int chip_id) const { return chip_id >=1 && chip_id <= 3; }
    bool showAll();
    bool clearChip(int id);
    bool clearAll();
    bool apply();
    bool& getApplied(){return applied_;}
};
