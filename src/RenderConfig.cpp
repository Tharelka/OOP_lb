#include "RenderConfig.h"
#include <fstream>
#include <iostream>

RenderConfig::RenderConfig() {
    setDefault();
}

void RenderConfig::setDefault() {
    config_["WallSymbol"] = '#';
    config_["FloorSymbol"] = '.';
    config_["PlayerSymbol"] = 'P';
    config_["EnemySymbol"] = 'E';
    config_["EnemyColor"] = "red";
    config_["WallColor"] = "blue";
    config_["StatusColor"] = "yellow";
}

void RenderConfig::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        setDefault();
        return;
    }

    std::map<std::string, std::string> newConfig;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#')
            continue;
        
        size_t pos = line.find('=');
        if (pos == std::string::npos)
            continue;
        
        std::string key = line.substr(0, pos);
        std::string value = line.substr(pos + 1);

        if (value.empty())
            continue;
        
        newConfig[key] = value;
    }

    if (validate(newConfig))
        config_ = newConfig;
}

bool RenderConfig::validate(std::map<std::string, std::string>& newConfigMap) {
    const std::string correctKeys[] = {"WallSymbol", "FloorSymbol", "PlayerSymbol", "EnemySymbol", "EnemyColor", 
                                       "WallColor", "StatusColor"};

    for (const std::string& key: correctKeys) {
        if (newConfigMap.find(key) == newConfigMap.end()) {
            return false;
        }
    }

    const std::string symbolKeys[] = {"WallSymbol", "FloorSymbol", "PlayerSymbol", "EnemySymbol"};
    for (const std::string& key: symbolKeys) {
        if (newConfigMap[key].length() != 1) {
            return false;
        }
    }

    const std::string colorKeys[] = {"EnemyColor", "WallColor", "StatusColor"};
    const std::string validColors[] = {"red", "green", "yellow", "blue", "magenta", "cyan", "white", "black"};

    for (const std::string& key: colorKeys) {
        bool isValidColor = false;
        for (const std::string& color: validColors) {
            if (newConfigMap[key] == color) {
                isValidColor = true;
                break;
            }
        }
        if (!isValidColor) {
            return false;
        }
    }

    return true;
}

char RenderConfig::getSymbol(const std::string& key, char defaultSymbol) const {
    auto it = config_.find(key);
    if (it == config_.end() || it->second.empty())
        return defaultSymbol;
    
    return it->second[0];
}

char RenderConfig::getWallSymbol() const {
    return getSymbol("WallSymbol", '#');
}

char RenderConfig::getFloorSymbol() const {
    return getSymbol("FloorSymbol", '.');
}

char RenderConfig::getPlayerSymbol() const {
    return getSymbol("PlayerSymbol", 'P');
}

char RenderConfig::getEnemySymbol() const {
    return getSymbol("EnemySymbol", 'E');
}

std::string RenderConfig::getColorForMode(const std::string& modeName) const {
    auto it = config_.find(modeName);
    if (it == config_.end())
        return "";
    
    return it->second;
}