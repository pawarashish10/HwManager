//
//  cmdParser.hpp
//  HwManager
//
//  Created by Ashish Pawar on 9/19/25.
//

#pragma once
#ifndef cmdParser_hpp
#define cmdParser_hpp
#endif /* cmdParser_hpp */
#include <stdio.h>
#include <string>
#include <vector>
#include "Logger/logger.h"
#include <algorithm>
#include <string>
#include <cctype>

class cmdParser{
private:
public:
    cmdParser() {}
    std::vector<std::string> parse(const std::string &line);
    static logLevel parseLogLevel(const std::string str);
};
