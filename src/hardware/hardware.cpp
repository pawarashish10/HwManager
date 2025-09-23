//
//  hardware.cpp
//  HwManager
//
//  Created by Ashish Pawar on 9/21/25.
//

#include "hardware/hardware.h"
hardware::hardware(bool& applied, const std::string& ttyPath)
    : applied_(applied) {
    if (!ttyPath.empty()) {
        hwStream_.open(ttyPath, std::ios::out);
        if (!hwStream_.is_open()) {
            LOG_E("Failed to open HW output at " + ttyPath + ", falling back to stdout");
            }
        }
    }
std::ostream& hardware::getStream() {
    return hwStream_.is_open() ? hwStream_ : std::cout;
}

void hardware::ping(){
    getStream() << "[HW] ping" << std::endl;
}
void hardware::blinkRed(){
    getStream() << "[HW] Red Blink" << std::endl;
}
void hardware::blinkGreen(){
    getStream() << "[HW] Green Blink" << std::endl;
}
void hardware::blink(){
    if(applied_)
        blinkGreen();
    else
        blinkRed();
}
