#pragma once

#include "Status.h"
#include "Robot.h"

class BurnStatus: public Status {
public:
    BurnStatus(int duration, int dmgPerStep);

    void update(StepPhase phase, Robot& owner) override;

    int modifyDamage(int dmg) override;

    bool canMove() const override;
    bool canUseAbility() override;
    bool isExpired() const override;

    std::string getName() const override;

    void merge(Status* other) override;

private:
    int stepDuration_;
    int dmgPerStep_;
};