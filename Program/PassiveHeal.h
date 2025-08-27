#pragma once
#include <vector>
#include <memory>
#include "Passive.h"
class PassiveHeal : public PassiveBase
{
public:
    PassiveHeal(ISkillOwner* owner)
        : PassiveBase(owner, 10.0f) {
    }

    void Activate(const std::vector<std::shared_ptr<ISkillOwner>>& enemies,
        const std::vector<std::shared_ptr<ISkillOwner>>& players) override {
        owner->Heal(1);
    }

    const char* GetName() const override { return "í‰ñ•œ"; }
};
