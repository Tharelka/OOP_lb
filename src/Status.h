#pragma once

#include <string>

class Robot;

enum class StepPhase {
    abilityAttempt,
    start,
    end
};

class Status {
public:
    virtual ~Status() = default;

    virtual void update(StepPhase phase, Robot& owner) = 0;

    virtual int modifyDamage(int incomingDamage) = 0;

    virtual bool canMove() const = 0;
    virtual bool canUseAbility() = 0;
    virtual bool isExpired() const = 0;

    virtual std::string getName() const = 0;

    virtual void merge(Status* other) = 0;
};