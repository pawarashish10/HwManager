//
//  chip.hpp
//  HwManager
//
//  Created by Ashish Pawar on 9/20/25.
//

#ifndef chip_hpp
#define chip_hpp
#include <stdio.h>
#endif /* chip_hpp */
#include<string>
class chip{
private:
    int chipId_;
    std::string description_;
    int mem_;
    std::string version_;
    bool configured_;
public:
    chip(int id);
    
    void setDescription(const std::string str);
    void setMem(const int &mem);
    void setVersion(const std::string& ver);
    
    std::string getDescription();
    int getMem();
    std::string getVersion();
    bool isConfigured();
    
    bool validate();
    
    bool clear();
};
