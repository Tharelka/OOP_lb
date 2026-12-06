#pragma once
#include <string>
#include <map>
#include "Cell.h"

class RenderConfig {
public:
    RenderConfig();

    void loadFromFile(const std::string& filename);

    char getWallSymbol() const;
    char getFloorSymbol() const;
    char getPlayerSymbol() const;
    char getEnemySymbol() const;

    std::string getColorForMode(const std::string& modeName) const;

private:
    std::map<std::string, std::string> config_;

    void setDefault();

    char getSymbol(const std::string& key, char defaultSymbol) const;

    bool validate(std::map<std::string, std::string>& newConfigMap);
};