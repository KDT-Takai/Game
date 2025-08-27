#pragma once
#include "ScreenBase.h"

// キャラクターマネージャー
#include "CharacterManager.h"

// デルタタイム
#include "deltatime.h"
// ゲームスピード
#include "GameSpeedManager.h"

// スキル
#include "Skill.h"

// UI
#include "UICharaState.h"
#include "UISkillBox.h"
// ユーティリティ関数群
#include "CharaUtil.h"
// マップ
#include "MapManager.h"

class Game : public ScreenBase
{
public:

	Game();
	virtual ~Game() = default;

	void Update() override;
	void Draw() override;
};