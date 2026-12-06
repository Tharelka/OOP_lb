#include "InputConfig.h"
#include <fstream>
#include <iostream>
#include <set>

InputConfig::InputConfig() {
    setDefaultControl();
}

void InputConfig::setDefaultControl() {
    keyMap_[GameAction::moveUp] = 'w';
    keyMap_[GameAction::moveDown] = 's';
    keyMap_[GameAction::moveLeft] = 'a';
    keyMap_[GameAction::moveRight] = 'd';
    keyMap_[GameAction::abilityHeal] = 'h';
    keyMap_[GameAction::abilityMelee] = 'g';
    keyMap_[GameAction::abilityRanged] = 'r';
    keyMap_[GameAction::abilityTeleport] = 't';
    keyMap_[GameAction::save] = 'c';
    keyMap_[GameAction::load] = 'l';
    keyMap_[GameAction::view] = 'v';
    keyMap_[GameAction::quit] = 'q';
}

char InputConfig::getKey(GameAction action) const {
    auto it = keyMap_.find(action);
    if (it != keyMap_.end())
        return it->second;
    
    return 0;
}

std::string InputConfig::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        setDefaultControl();
        return "Файл конфигурации управления не найден. Используются стандартные настройки";
    }

    std::map<GameAction, char> newMap;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty() || line[0] == '#')
            continue;
        
        size_t pos = line.find('=');
        if (pos == std::string::npos)
            continue;
        
        std::string actionName = line.substr(0, pos);
        std::string keyStr = line.substr(pos + 1);

        if (keyStr.length() != 1)
            continue;
        
        char key = keyStr[0];

        GameAction action;
        if (actionName == "Up") action = GameAction::moveUp;
        else if (actionName == "Down") action = GameAction::moveDown;
        else if (actionName == "Left") action = GameAction::moveLeft;
        else if (actionName == "Right") action = GameAction::moveRight;
        else if (actionName == "Heal") action = GameAction::abilityHeal;
        else if (actionName == "Melee") action = GameAction::abilityMelee;
        else if (actionName == "Ranged") action = GameAction::abilityRanged;
        else if (actionName == "Teleport") action = GameAction::abilityTeleport;
        else if (actionName == "Save") action = GameAction::save;
        else if (actionName == "Load") action = GameAction::load;
        else if (actionName == "View") action = GameAction::view;
        else if (actionName == "Quit") action = GameAction::quit;
        else continue;

        newMap[action] = key;
    }

    if (!validate(newMap) || newMap.size() < 12) {
        setDefaultControl();
        return "Файл конфигурации управления не найден. Используются стандартные настройки";
    } else {
        keyMap_ = newMap;
        return "Конфигурация управления загружена";
    }
}

bool InputConfig::validate(std::map<GameAction, char>& newKeysMap) const{
    std::set<char> usedKeys; 
    bool valid = true;
    for (const auto& pair: newKeysMap) {
        if (usedKeys.count(pair.second)) {
            valid = false;
            break;
        }

        usedKeys.insert(pair.second);
    }

    return valid;
}