#pragma once
#include <vector>
#include <memory>
#include "Skill.h"

class ShieldSkill : public EXSkillBase {
public:
    ShieldSkill(ISkillOwner* owner)
        : EXSkillBase(owner, 10.0f) {} // 3.5秒クールタイム

    void Activate(const std::vector<std::shared_ptr<ISkillOwner>>& enemies, const std::vector<std::shared_ptr<ISkillOwner>>& players) override {
        for (auto& e : players) {
            e->AddShield(500, 5);
        }
    }

    const char* GetName() const override { return "シールド"; }
};