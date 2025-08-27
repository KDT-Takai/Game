#include "playerfactory.h"
#include "player.h"
#include "SkillFactory.h"
#include "PassiveFactory.h"

/// <summary>
/// プレイヤーデータ
/// </summary>
/// ID、名前、ヒットポイント、攻撃力、防御力、治癒力、会心率、会心ダメージ、射程距離、攻撃速度、画像ハンドル、タイプ、経験値の量
const Player::PlayerData PlayerFactory::PlayerTable[] = {
	{BaseState{0,"PChara1" , 1000, 45, 30, 30, 50, 130, 80, 1, -1, TYPE::FORM::FIGHTER}, 0},
	{BaseState{1,"PChara2" , 2000, 42, 30, 30, 50, 130, 80, 1, -1, TYPE::FORM::FIGHTER}, 0},
	{BaseState{2,"PChara3" , 2000, 20, 12, 30, 50, 130, 360, 2, -1, TYPE::FORM::FIGHTER}, 0},
	{BaseState{3,"PChara4" , 2000, 28, 12, 30, 50, 130, 300, 2, -1, TYPE::FORM::FIGHTER}, 0},
	{BaseState{4,"PChara5" , 2000, 25, 12, 30, 50, 130, 100, 2, -1, TYPE::FORM::FIGHTER}, 0},
};

const int PlayerFactory::PlayerTableSize = sizeof(PlayerTable) / sizeof(Player::PlayerData);

// プレイヤーキャラクター生成
std::unique_ptr<CharaBody> PlayerFactory::CreatePlayer(int ID, int level, Pos pos) {
    for (int i = 0; i < PlayerFactory::PlayerTableSize; ++i) {
        if (PlayerFactory::PlayerTable[i].baseState.id == ID) {
            auto player = std::make_unique<Player>(
                PlayerFactory::PlayerTable[i].baseState,
                level,
                pos,
                PlayerFactory::PlayerTable[i].exp_point
            );

            // スキルをセット
            switch (ID) {
            case 0: player->SetEXSkill(SkillFactory::CreateSkill("Bomb", player.get())); break;
            case 1: player->SetEXSkill(SkillFactory::CreateSkill("AllHeal", player.get())); break;
            case 2: player->SetEXSkill(SkillFactory::CreateSkill("Shield", player.get())); break;
            case 3: player->SetEXSkill(SkillFactory::CreateSkill("AtkSpeed", player.get())); break;
            case 4: player->SetEXSkill(SkillFactory::CreateSkill("Heal", player.get())); break;
            default: break;
            }
            // パッシブをセット
            switch (ID) {
            case 0: player->SetPassive(PassiveFactory::CreatePassive("Berserker", player.get())); break;
            case 1: player->SetPassive(PassiveFactory::CreatePassive("HalfShield", player.get())); break;
            case 2: player->SetPassive(PassiveFactory::CreatePassive("Heal", player.get())); break;
            case 3: player->SetPassive(PassiveFactory::CreatePassive("HalfShield", player.get())); break;
            case 4: player->SetPassive(PassiveFactory::CreatePassive("Heal", player.get())); break;
            default: break;
            }

            return player;
        }
    }
    return nullptr;
}