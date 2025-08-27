#pragma once
#include <vector>
#include <memory>
#include "Skill.h"

class BombSkill : public EXSkillBase {
public:
    BombSkill(ISkillOwner* owner)
        : EXSkillBase(owner, 4.0f) {} // 3.5秒クールタイム

    void Activate(const std::vector<std::shared_ptr<ISkillOwner>>& enemies, const std::vector<std::shared_ptr<ISkillOwner>>& players) override {
        for (auto& e : enemies) {
        int damage = BattleSystem::Instance().CalculateDamage(owner, e);
            e->Damage(damage + 100);
        }
    }

    const char* GetName() const override { return "爆弾"; }
};