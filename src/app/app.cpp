//
//  app.cpp
//  HwManager
//
//  Created by Ashish Pawar on 9/20/25.
//

#include "app/app.h"
#include <algorithm>
#include <string>
//#include "cmdParser.h"

app::app(const std::string& hwPath)
    : parser_(),
      chipMgr_(),
      timeMgr_(),
      hwr_(chipMgr_.getApplied(), hwPath) {}

void app::run(){
    std::string line;
    std::vector<std::string> res;
    while(true){
        std::cout<<"> ";
        if(!(std::getline(std::cin,line))) break;
        if (res.empty()) {
            continue;
        }
        res=parser_.parse(line);
        if(res[0]=="quit" || res[0]=="exit"){
            std::cout<<"[ok]"<<std::endl;
            break;
        }else if(res[0]=="chip"){
            if(handleChip(res)){
                std::cout<<"[ok]"<<std::endl;
            }else { std::cout<<"[failed]"<<std::endl;}
            
        }else if(res[0]=="apply"){
            //std::cout<<"handle apply"<<std::endl;
            if(handleApply(res)){
                std::cout<<"[ok]"<<std::endl;
            }else { std::cout<<"[failed]"<<std::endl;}
        }else if(res[0]=="timer"){
            //std::cout<<"handle timer"<<std::endl;
            if(handleTimer(res)){
                std::cout<<"[ok]"<<std::endl;
            }else { std::cout<<"[failed]"<<std::endl;}
        } else if(res[0]=="help"){
            //std::cout<<"handle help"<<std::endl;
            if(handleHelp(res)){
                std::cout<<"[ok]"<<std::endl;
            }else { std::cout<<"[failed]"<<std::endl;}
        }else{
            std::cout<<"Incorrect command \n Please use 'help' command to know usage"<<std::endl;
        }
    }
}
bool to_int(const std::string & str, int & v){
    try {
        size_t idx=0;
        int tmp = std::stoi(str, &idx);
        if (idx != str.size()) return false;
        v = tmp;
        return true;
    } catch (...) {
        return false;
    }
}

bool app::handleChip(std::vector<std::string> cmd){
    if (cmd.size() < 2) {
        LOG_E("Invalid command. Use 'help' for usage.");
        return false;
    }
    
    int id;
    std::string desc = "";
    std::string ver = "";
    int mem=0;
    
    if(cmd[1] == "set"){
        if (cmd.size() < 3) {
            LOG_E("Usage: chip set <id> [-desc=...] [-mem=...] [-ver=...]");
            return false;
        }
        if(!to_int(cmd[2],id) && !chipMgr_.valid_id(id)){
            LOG_E("Invalid chipId");
            return false;
        }
        //if(!to_int(cmd[2],id)) return false;
        for(int i = 3; i < cmd.size(); i++){
            if (cmd[i].rfind("-desc=", 0) == 0) {
                desc = cmd[i].substr(6);
                while (i + 1 < cmd.size() && cmd[i + 1].rfind("-", 0) != 0) {
                    desc += " " + cmd[++i];
                }
            } else if (cmd[i].rfind("-mem=", 0) == 0) {
                if (!to_int(cmd[i].substr(5), mem)) {
                    LOG_E("Invalid mem input");
                    return false;
                }
            } else if (cmd[i].rfind("-ver=", 0) == 0) {
                ver = cmd[i].substr(5);
                while (i + 1 < cmd.size() && cmd[i + 1].rfind("-", 0) != 0) {
                    ver += " " + cmd[++i];
                }
            } else {
                LOG_E("Unknown option: " + cmd[i]);
                LOG_E("Please enter inputs correctly: use help");
                return false;
            }
        }
        //std::cout << id << desc << ver << mem << std::endl;
        return chipMgr_.configureChip(id, desc, ver, mem);
    } else if(cmd[1] == "show"){
        if (cmd.size() < 3) {
            LOG_E("Invalid input, Usage: chip show <id>");
            return false;
        }
        if(!to_int(cmd[2],id)){
            LOG_E("Invalid chipId");
            return false;
        }
        return chipMgr_.showChip(id);
    } else if(cmd[1] == "showAll"){
        if (cmd.size() > 2) {
            LOG_E("Invalid input, Usage: chip show <id>");
            return false;
        }
        return chipMgr_.showAll();
    } else if (cmd[1] == "clear") {
        if (cmd.size() < 3) {
            LOG_E("Usage: chip clear <id>");
            return false;
        }
        if (!to_int(cmd[2], id)) {
            LOG_E("Invalid chipId");
            return false;
        }
        return chipMgr_.clearChip(id);

    } else if (cmd[1] == "clearAll") {
        if (cmd.size() > 2) {
            LOG_E("Invalid input, Usage: chip clearAll");
            return false;
        }
        return chipMgr_.clearAll();

    }else{
        LOG_E("Unknown subcommand. Use 'chip help' for usage.");
        return false;
    }
    return false;
}

bool app::handleApply(std::vector<std::string> cmd){
    if (cmd.size() > 1) {
        LOG_E("Invalid input, Usage: apply");
        return false;
    }
    return chipMgr_.apply();
}

bool app::handleTimer(std::vector<std::string> cmd){
    if (cmd.size() < 2) {
        LOG_E("Invalid command. Use 'help' for usage.");
        return false;
    }
    int id = 0;
    int sec = 0;
    if (cmd[1] == "add") {
        if (cmd.size() < 3 || !to_int(cmd[2], sec) || sec <= 0) {
            LOG_E("Usage: timer add <sec>");
            return false;
        }
        return timeMgr_.addTimer(sec, [this] {
            hwr_.ping();
            hwr_.blink();
        });
    } else if(cmd[1] == "set"){
        if (cmd.size() < 4 || !to_int(cmd[2], id) || !to_int(cmd[3], sec)) {
            LOG_E("Usage: timer set <index> <sec>");
            return false;
        }
        if (id < 1 || id > MAX_TIMERS) {
            LOG_E("invalid timer ID");
            return false;
        }
        return timeMgr_.resetTimer(id, sec);
    } else if(cmd[1] == "reset"){
        if (cmd.size() < 3 || !to_int(cmd[2], id)) {
            LOG_E("Usage: timer reset <index>");
            return false;
        }
        if (id < 1 || id > MAX_TIMERS) {
            LOG_E("Invalid Timer index");
            return false;
        }
        return timeMgr_.resetTimer(id, timeMgr_.getInterval(id));
    } else if (cmd[1] == "clear") {
        if (cmd.size() < 3 || !to_int(cmd[2], id)) {
            LOG_E("Usage: timer clear <index>");
            return false;
        }
        if (id < 1 || id > MAX_TIMERS) {
            LOG_E("Invalid Timer index ");
            return false;
        }
        return timeMgr_.clearTimer(id);

    } else if (cmd[1] == "clearAll") {
        if (cmd.size() > 2) {
            LOG_E("Usage: timer clearAll");
            return false;
        }
        return timeMgr_.clearAll();
    } else if (cmd[1] == "list") {
        return timeMgr_.listTimers();
    } else{
        LOG_E("Unknown subcommand. Use 'help' for usage.");
        return false;
    }
    return false;
}

bool app::handleHelp(std::vector<std::string> cmd) {
    if (cmd.size() > 1) {
        std::cerr << "Usage: help   (no extra arguments)" << std::endl;
        return false;
    }

    std::cout << "Hardware Manager interactive shell\n";
    std::cout << "Available commands:\n";

    std::cout << "  chip set <id> [-desc=...] [-mem=...] [-ver=...]\n";
    std::cout << "  chip show <id>\n";
    std::cout << "  chip showAll\n";
    std::cout << "  chip clear <id>\n";
    std::cout << "  chip clearAll\n\n";

    std::cout << "  apply\n\n";

    std::cout << "  timer add <sec>\n";
    std::cout << "  timer set <id> <sec>\n";
    std::cout << "  timer reset <id>\n";
    std::cout << "  timer clear <id>\n";
    std::cout << "  timer clearAll\n";
    std::cout << "  timer list\n\n";

    std::cout << "  quit\n";
    std::cout << "  exit\n\n";
    
    std::cout << "  help\n";

    return true;
}
