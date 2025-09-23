//
//  cmdParser.cpp
//  HwManager
//
//  Created by Ashish Pawar on 9/19/25.
//

#include "cmdParser/cmdParser.h"
#include <sstream>
#include <iomanip> 

std::vector<std::string> cmdParser::parse(const std::string &line){
    std::vector<std::string> res;
    std::istringstream iss(line);
    std::string word;
    while(iss>>std::quoted(word)){
        res.push_back(word);
    }
    return res;
}

logLevel cmdParser::parseLogLevel(const std::string str){
    std::string s = str;
    std::transform(s.begin(), s.end(), s.begin(), ::tolower);
    if (s == "debug") return logLevel::DBUG;
    if (s == "info")  return logLevel::INFO;
    if (s == "warn" || s=="warning")  return logLevel::WARN;
    if (s == "error") return logLevel::ERROR;
    return logLevel::INFO;
}
