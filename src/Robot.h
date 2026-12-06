#pragma once

#include <vector>
#include "Ability.h"
#include "Status.h"
#include "Cell.h"
#include "GameConfig.h"

enum class Team {
    Player,
    Enemy
};

enum class Action {
    Move,
    Heal,
    Attack,
    notEnergy,
    noAction,
};

class Robot {
public:
    Robot(Team team, int attack, int maxHealth, int maxEnergy);

    ~Robot();

    Robot(const Robot&) = delete;
    Robot& operator=(const Robot&) = delete;

    Team getTeam() const;
    int getAttack() const;
    int getLevel() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getEnergy() const;
    int getMaxEnergy() const;
    int getExperience() const;
    int getExperienceToLvlUp() const;

    bool isEnemy(const Robot& other) const;
    bool isAlive() const;

    void heal(int hp);
    void haveDamage(int damage, bool ingoreShield = false);
    bool spendEnergy(int energy);
    void resEnergy();
    bool addExperience(int exp);
    Action interaction(Robot& other);

    void addAbility(Ability* ability);
    std::vector<Ability*> getAbilities() const;
    bool useAbility(int index, World& world, const Position& targetPos);
    bool useAbilityOnRobot(int index, World& world, Robot& target);
    bool hasAbility(const std::string& name) const;
    int findAbilityIndex(const std::string& name) const;

    void addStatus(Status* status);
    void clearStatuses();
    void processStatus(StepPhase phase);
    bool canMove() const;
    bool canUseAbility() const;
    std::vector<std::string> getActiveStatusNames() const;

    void applyCellStatus(CellStatusType type);
    
    void setLvl(int lvl);
    void setExp(int exp, int expToLvlUp);
    void setHealth(int hp);

private:
    void levelUp();

    Team team_;
    int attack_;
    int level_;

    int health_;
    int maxHealth_;

    int energy_;
    int maxEnergy_;
    int resEnergy_;

    int experience_;
    int experienceToLvlUp_;

    std::vector<Ability*> abilities_;
    std::vector<Status*> statuses_;
};