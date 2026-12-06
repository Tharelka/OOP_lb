#pragma once

#include "Status.h"

class OverloadStatus: public Status {
public:
    OverloadStatus();

    void update(StepPhase phase, Robot& owner) override;

    int modifyDamage(int dmg) override;

    bool canMove() const override;
    bool canUseAbility() override;
    bool isExpired() const override;

    std::string getName() const override;

    void merge(Status* other) override;

private:
    bool isActive_;
};