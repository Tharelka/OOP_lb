#include "Robot.h"
#include "SlowStatus.h"
#include "BurnStatus.h"
#include "ShieldStatus.h"
#include "OverloadStatus.h"
#include <stdexcept>

Robot::Robot(Team team, int attack, int maxHealth, int maxEnergy)
    :   team_(team),
        attack_(attack),
        level_(1),
        health_(maxHealth),
        maxHealth_(maxHealth),
        energy_(maxEnergy),
        maxEnergy_(maxEnergy),
        resEnergy_(START_ENERGY_REGEN),
        experience_(0),
        experienceToLvlUp_(START_EXP_TO_LVL_UP) {
            if (attack < 0 || maxHealth <= 0 || maxEnergy < 0)
                throw std::invalid_argument("Неккоректные характеристики робота");
        }

Robot::~Robot() {
    for (Ability* ability: abilities_) {
        delete ability;
    }

    for (Status* status: statuses_) {
        delete status;
    }
}

Team Robot::getTeam() const {
    return team_;
}

int Robot::getAttack() const {
    return attack_;
}

int Robot::getLevel() const {
    return level_;
}

int Robot::getHealth() const {
    return health_;
}

int Robot::getMaxHealth() const {
    return maxHealth_;
}

int Robot::getEnergy() const {
    return energy_;
}

int Robot::getMaxEnergy() const {
    return maxEnergy_;
}

int Robot::getExperience() const {
    return experience_;
}

int Robot::getExperienceToLvlUp() const {
    return experienceToLvlUp_;
}

bool Robot::isEnemy(const Robot& other) const {
    return team_ != other.team_;
}

bool Robot::isAlive() const {
    return health_ > 0;
}

void Robot::heal(int hp) {
    if (hp < 0 || !isAlive()) return;

    health_ += hp;

    if (health_ > maxHealth_) health_ = maxHealth_; 
}

void Robot::haveDamage(int damage, bool ignoreShield) {
    if (damage < 0) return;

    int finalDamage = damage;
    if (!ignoreShield) {
        for (Status* status: statuses_)
            finalDamage = status->modifyDamage(finalDamage);
    }

    health_ -= finalDamage;
    if (health_ < 0) health_ = 0;
}

bool Robot::spendEnergy(int energy) {
    if (energy < 0 || energy_ < energy) return false;

    energy_ -= energy;

    return true;
}

void Robot::resEnergy() {
    energy_ = energy_ + resEnergy_;
    if (energy_ > maxEnergy_) energy_ = maxEnergy_;
}

bool Robot::addExperience(int exp) {
    if (exp <= 0 || !isAlive()) return false;
    if (experienceToLvlUp_ <= 0) return false;

    experience_ += exp;
    bool leveledUp = false;

    while (experience_ >= experienceToLvlUp_) {
        experience_ -= experienceToLvlUp_;
        levelUp();
        leveledUp = true;
    }

    return leveledUp;
}

void Robot::levelUp() {
    level_ += 1;
    attack_ += LVL_UP_ATTACK_BONUS;

    maxHealth_ += LVL_UP_MAX_HEALTH_BONUS;
    health_ += LVL_UP_CURRENT_HEALTH_BONUS;

    maxEnergy_ += LVL_UP_MAX_ENERGY_BONUS;
    energy_ += LVL_UP_CURRENT_ENERGY_BONUS;

    experienceToLvlUp_ *= LVL_UP_EXP_MULTIPLIER;
}

Action Robot::interaction(Robot& other) {
    if (&other == this || !isAlive() || !other.isAlive()) return Action::noAction;

    if (isEnemy(other)) {

        if (!spendEnergy(ATTACK_ENERGY_COST))
            return Action::notEnergy;

        other.haveDamage(attack_);

        if (!other.isAlive())
            addExperience(KILL_EXP);

        return Action::Attack;
    }

    if (!isEnemy(other)) {
        other.heal(attack_ / 2);
        return Action::Heal;
    }

    return Action::noAction;
}

void Robot::addAbility(Ability* ability) {
    if (ability != nullptr)
        abilities_.push_back(ability);
}

std::vector<Ability*> Robot::getAbilities() const {
    return abilities_;
}

bool Robot::useAbility(int index, World& world, const Position& targetPos) {
    if (!canUseAbility() || index < 0 || index >= abilities_.size()) {

        for (Status* status: statuses_)
            status->update(StepPhase::abilityAttempt, *this);

        return false;
    }
    
    if (!spendEnergy(abilities_[index]->getEnergyCost()))
        return false;
    
    return abilities_[index]->use(*this, world, targetPos);
}

bool Robot::hasAbility(const std::string& name) const {
    for (Ability* ability : abilities_) {
        if (ability->getNameAbility() == name)
            return true;
    }

    return false;
}

int Robot::findAbilityIndex(const std::string& name) const {
    for (int i = 0; i < abilities_.size(); ++i) {
        if (abilities_[i]->getNameAbility() == name)
            return i;
    }

    return -1;
}

void Robot::addStatus(Status* status) {
    if (status == nullptr)
        return;
    
    for (Status* existing: statuses_) {
        if (existing->getName() == status->getName()) {
            existing->merge(status);
            delete status;
            return;
        }
    }

    statuses_.push_back(status);
}

void Robot::clearStatuses() {
    for (Status* status: statuses_) {
        delete status;
    }
    
    statuses_.clear();
}

void Robot::processStatus(StepPhase phase) {

    for (Status* status: statuses_)
        status->update(phase, *this);
    
    if (phase == StepPhase::end) {
        for (int i = 0; i < statuses_.size(); ++i) {
            if (statuses_[i]->isExpired()) {
                delete statuses_[i];
                statuses_.erase(statuses_.begin() + i);
                --i;
            }
        }
    }

}

bool Robot::canMove() const {
    for (Status* status: statuses_) {
        if (!status->canMove())
            return false;
    }

    return true;
}

bool Robot::canUseAbility() const {
    for (Status* status: statuses_) {
        if (!status->canUseAbility())
            return false;
    }

    return true;
}

std::vector<std::string> Robot::getActiveStatusNames() const {
    std::vector<std::string> names;
    for (Status* status : statuses_) {
        names.push_back(status->getName());
    }

    return names;
}

void Robot::applyCellStatus(CellStatusType type) {
    if (type == CellStatusType::Slow) {
        addStatus(new SlowStatus());
    } else if (type == CellStatusType::Overload) {
        addStatus(new OverloadStatus());
    } else if (type == CellStatusType::Burn) {
        addStatus(new BurnStatus(BURN_DURATION, BURN_DAMAGE));
    } else if (type == CellStatusType::Shield) {
        addStatus(new ShieldStatus(SHIELD_AMOUNT));
    }
}

void Robot::setLvl(int lvl) {
    level_ = lvl;
}

void Robot::setExp(int exp, int expToLvlUp) {
    experience_ = exp;
    experienceToLvlUp_ = expToLvlUp;

    if (experienceToLvlUp_ <= 0)
        experienceToLvlUp_ = START_EXP_TO_LVL_UP;
}

void Robot::setHealth(int hp) {
    if (hp < 0)
        hp = 0;
    if (hp > maxHealth_)
        hp = maxHealth_;
    
    health_ = hp;
}