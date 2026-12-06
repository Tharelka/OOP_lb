#pragma once
#include <string>
#include <map>

enum class GameAction {
    moveUp,
    moveDown,
    moveLeft,
    moveRight,
    abilityHeal,
    abilityMelee,
    abilityRanged,
    abilityTeleport,
    save,
    load,
    view,
    quit
};

class InputConfig {
public:
    InputConfig();

    std::string loadFromFile(const std::string& filename);

    char getKey(GameAction action) const;

private:
    std::map<GameAction, char> keyMap_;

    void setDefaultControl();

    bool validate(std::map<GameAction, char>& newKeysMap) const;
};

