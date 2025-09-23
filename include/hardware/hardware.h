//
//  hardware.hpp
//  HwManager
//
//  Created by Ashish Pawar on 9/21/25.
//
#pragma once
#ifndef hardware_hpp
#define hardware_hpp
#include <stdio.h>
#endif /* hardware_hpp */
#include <iostream>
#include <fstream>
#include "Logger/logger.h"

class hardware{
private:
    bool & applied_;
    std::ofstream hwStream_;
    std::ostream& getStream();
public:
    explicit hardware(bool& applied, const std::string & ttypath = "");
    void ping();
    void blinkRed();
    void blinkGreen();
    void blink();
};
