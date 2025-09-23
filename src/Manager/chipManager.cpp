//
//  chipManager.cpp
//  HwManager
//
//  Created by Ashish Pawar on 9/20/25.
//

#include "Manager/chipManager.h"

chipManager::chipManager():applied_(false), dirty_(true), chip_({chip(1),chip(2),chip(3)}){}

bool chipManager::configureChip(int id, std::string desc, std::string ver, int mem){
    if(!valid_id(id)){
        LOG_E("Chip Id can only be between 1..3");
        return false;
    }
    std::lock_guard<std::mutex> lock(mtx_);
    chip& c = chip_[id - 1];
    bool updated = false;
    if (!desc.empty()) {
        if (c.getDescription().empty()) {
            c.setDescription(desc);
            updated = true;
        } else {
            LOG_E("Description for chip " + std::to_string(id) + " already exists");
            LOG_W("Can not overrrise, Please clear first");
        }
    }
    if (mem > 0) {
        if (c.getMem() == 0) {
            c.setMem(mem);
            updated = true;
        } else {
            LOG_E("Memory size for chip " + std::to_string(id) + " already exists");
            LOG_W("Can not overrrise, Please clear first");
        }
    }
    if (!ver.empty()) {
        if (c.getVersion().empty()) {
            c.setVersion(ver);
            updated = true;
        } else {
            LOG_E("Version for chip " + std::to_string(id) + " already exists");
            LOG_W("Can not overrrise, Please clear first");
        }
    }

    if (updated) {
        dirty_ = true;
        return true;
    }
    return false;
}

bool chipManager::showChip(int id) {
    std::lock_guard<std::mutex> lock(mtx_);
    
    if (!valid_id(id)) {
        LOG_E("chip id invalid");
        return false;
    }
    chip& c = chip_[id-1];
    std::cout << "Chip ID       : " << id << std::endl;
    std::cout << "Description   : " << chip_[id-1].getDescription() << std::endl;
    std::cout << "Memory (MB)   : " << chip_[id-1].getMem() << std::endl;
    std::cout << "Version       : " << chip_[id-1].getVersion() << std::endl;
    std::cout << "Configured    : " << (c.isConfigured() ? "Yes" : "No") << std::endl;
    return true;
}

bool chipManager::showAll() {
    std::lock_guard<std::mutex> lock(mtx_);

    for (size_t i = 0; i < chip_.size(); i++) {
        chip& c = chip_[i];

        std::cout << "---------------" << std::endl;
        std::cout << "Chip ID       : " << (i + 1) << std::endl;
        std::cout << "Description   : " << c.getDescription() << std::endl;
        std::cout << "Memory (MB)   : " << c.getMem() << std::endl;
        std::cout << "Version       : " << c.getVersion() << std::endl;
        std::cout << "Configured    : " << (c.isConfigured() ? "Yes" : "No") << std::endl;
    }
    return true;
}

bool chipManager::clearChip(int id) {
    std::lock_guard<std::mutex> lock(mtx_);
    if (!valid_id(id)) {
        LOG_E("Invalid chip id: " + std::to_string(id));
        return false;
    }
    if (!chip_[id - 1].clear()) {
        LOG_E("Failed to clear chip " + std::to_string(id));
        return false;
    }
    dirty_ = true;
    applied_ = false;
    LOG_I("Chip " + std::to_string(id) + " cleared successfully");
    return true;
}

bool chipManager::clearAll() {
    std::lock_guard<std::mutex> lock(mtx_);
    bool success = true;

    for (int i = 0; i < static_cast<int>(chip_.size()); i++) {
        if (!chip_[i].clear()) {
            LOG_E("Failed to clear chip " + std::to_string(i + 1));
            success = false;
        }
    }
    if (success) {
        dirty_ = true;
        applied_ = false;
        LOG_I("All chips cleared successfully");
        return true;
    } else {
        LOG_E("Some chips failed to clear");
        return false;
    }
}

bool chipManager::apply(){
    std::lock_guard<std::mutex> lock(mtx_);
    if (!dirty_) {
        LOG_I("No pending changes to apply");
        return true;
    }
    for (int i = 0; i < chip_.size(); i++) {
        if (!chip_[i].isConfigured()) {
            LOG_E("Cannot apply: chip " + std::to_string(i + 1) + " is not fully configured");
            return false;
        }
    }
    std::cout << "[hw] Applying configuration for all chips..." << std::endl;
    for (int i = 0; i < chip_.size(); i++) {
        std::cout << "[hw] Chip " << (i + 1)
                << " desc=" << chip_[i].getDescription()
                << " mem="  << chip_[i].getMem()
                << " ver="  << chip_[i].getVersion()
                << std::endl;
    }
    applied_ = true;
    dirty_   = false;
    LOG_I("Configuration successfully applied to hardware");
    return true;
}
