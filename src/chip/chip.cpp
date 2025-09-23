//
//  chip.cpp
//  HwManager
//
//  Created by Ashish Pawar on 9/20/25.
//

#include "chip/chip.h"

chip::chip(int id){
    chipId_ = id;
    mem_=0;
    configured_ = false;
}

void chip::setDescription(const std::string str){
    description_ = str;
    configured_ = validate();
}

void chip::setVersion(const std::string &ver){
    version_ = ver;
    configured_ = validate();
}

void chip::setMem(const int &mem){
    mem_ = mem;
    configured_ = validate();
}

std::string chip::getDescription(){
    return description_;
}

std::string chip::getVersion(){
    return version_;
}

int chip::getMem(){
    return mem_;
}

bool chip::isConfigured() {
    return configured_;
}
bool chip::validate(){
    return !description_.empty() && !version_.empty() && (mem_ > 0);
}

bool chip::clear() {
    description_.clear();
    version_.clear();
    mem_ = 0;
    configured_ = false;
    return true;
}

