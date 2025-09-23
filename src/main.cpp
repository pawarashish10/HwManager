//
//  main.cpp
//  HwManager
//
//  Created by Ashish Pawar on 9/19/25.
//

#include "Logger/logger.h"
#include <iostream>
#include "cmdParser/cmdParser.h"
#include "app/app.h"

int main(int argc, const char * argv[]) {
    logLevel lvl = logLevel::INFO;
    std::string hwPath = "";
    for(int i = 1; i < argc; i++){
        std::string a = argv[i];
        std::string logCheck = "--log-level=";
        std::string hwCheck  = "--hw-output=";
        
        if(a.rfind(logCheck,0)==0){
            lvl = cmdParser::parseLogLevel(a.substr(logCheck.size()));
        } else if (a.rfind(hwCheck, 0) == 0) {
            hwPath = a.substr(hwCheck.size());
        } else {
            // invalid argument
            std::string err = "Invalid argument: " + a;
            std::cerr << err << std::endl;
            std::cerr << "Usage: " << argv[0]
            << " [--log-level=debug|info|warn|error]"
            << " [--hw-output=/dev/pts/X]"
            << std::endl;
            return 1;
        }
        logger::instance().setLevel(lvl);
    }
    LOG_I("Statrting the App");
    app a(hwPath);
    a.run();
    LOG_I("Ending the App");
    
    /*LOG_I("info msg");
    LOG_D("debug msg");
    LOG_W("warning msg");
    LOG_E("error msg");*/
}
