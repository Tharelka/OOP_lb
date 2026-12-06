#pragma once
#include "Status.h"
#include "GameConfig.h"

class ShieldStatus: public Status {
public:
    ShieldStatus(int shieldAmount);

    void update(StepPhase phase, Robot& owner) override;

    int modifyDamage(int dmg) override;

    bool canMove() const override;
    bool canUseAbility() override;
    bool isExpired() const override;

    std::string getName() const override;

    void merge(Status* other) override;

private:
    int shieldAmount_;
};