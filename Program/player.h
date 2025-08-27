#pragma once
#include "DxLib.h"
#include "body.h"
#include "define.h"
// バトルシステム
#include "battlesystem.h"
// ステータスファイル
#include "CharaState.h"

class Player : public CharaBody {
public:

	struct PlayerData
	{
		// ベースステータス
		BaseState baseState;
		// 経験値量（自身が持っている）
		int exp_point;
		// スキル
//		const char* skillName;
	};

protected:

	int expPoint;

public:
	Player(const BaseState& data, int level, Pos pos, const int exp) : CharaBody(data, level, pos), expPoint(exp){}
	~Player() {}

	void Move(const std::vector<std::shared_ptr<ISkillOwner>>& enemies) override {
		if (enemies.empty()) return;
		// 最も近い敵を探して移動
	//	CharaBody* target = nullptr;
	//	float minDist = std::numeric_limits<float>::max();
	//	for (const auto& enemy : enemies) {
	//		if (!enemy->CheckHp()) continue;
	//		float dist = GetPos().DistanceTo(enemy->GetPos());
	//		if (dist < minDist) {
	//			minDist = dist;
	//			target = enemy.get();
	//		}
	//	}
	//	if (!target) return;

//		CharaBody* target = battle.GetClickedEnemy(enemies);
//		if (!target) return;

		// 敵の中からターゲットを選ぶ処理（例: 最初の敵）
		ISkillOwner* target = enemies[0].get();

		BattleSystem::Instance().MoveToTarget(this, target, basestate.rg);
		BattleSystem::Instance().AttackNearestEnemy(this, enemies, basestate.rg, basestate.atk_spd); // basestate.rg以内なら攻撃
	}

	/// <summary>
	/// 更新処理
	/// </summary>
	void Update(const std::vector<std::shared_ptr<ISkillOwner>>& enemies) override {
		CharaBody::Update(enemies);
	}

	/// <summary>
	/// 描画処理
	/// </summary>
	void Draw() override {
#ifndef	 DEBUG
		switch (basestate.handle) {
		case -1:
			ResourceManager::Instance().ShowImageLoadError("player.png", "Player");
			
			break;
		default:
			break;
		}
#endif // DEBUG
		CharaBody::Draw();
		DrawUI();
	}

	void DrawUI() {
		// 右下固定位置に表示
	//	skillManager.DrawUI(500, 400); // 座標は調整してOK
	}
};