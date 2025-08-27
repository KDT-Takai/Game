#include "Game.h"

Game::Game() {
	// キャラクター生成
	for (int num = 0; num < 4; num++) {
		auto player = PlayerFactory::CreatePlayer(num, 30, Pos(300, 100 * (num + 1)));
		CharacterManager::Instance().AddPlayer(std::move(player));
	}
	// 敵生成
	MapManager::Instance().SpawnEnemies();

	UISkillBox::Instance().Init(CharacterManager::Instance().GetPlayers());	// スキルボックス
	GameSpeedManager::Instance().ResetGameSpeed();	// ゲームスピードリセット
}

/// <summary>
/// 画面更新処理
/// </summary>
void Game::Update() {
	// ------ system ------ 
	GameSpeedManager::Instance().Update();	// ゲームスピード調整
	// ------ game system ------
	MapManager::Instance().UpdateProgress(Time::Instance().GetDeltaScale());														// 毎フレーム更新
	CharaUtil::Instance().SeparateAllBodies(CharacterManager::Instance().GetAllBodies(), 40.0f);	// 衝突回避
	CharacterManager::Instance().Update();															// キャラクターアップデート
	// ------ game skill ------
	// EXスキルのクールダウンを進める
	EXSkillCooldownManager::Instance().Update(Time::Instance().GetDeltaScale());
	// ------ game ui ------
	UICharaStatus::Instance().Update(CharacterManager::Instance().GetAllBodies());		// キャラクターステータス
	UISkillBox::Instance().Update();	// スキルボックス
	// ------ game effect ------
	auto& Player = CharacterManager::Instance().GetPlayers();
	for (auto& p : Player) p->ActivatePassive(CharacterManager::Instance().GetEnemies(), CharacterManager::Instance().GetPlayers());
	auto& Enemy = CharacterManager::Instance().GetEnemies();
	for (auto& e : Enemy) e->ActivatePassive(CharacterManager::Instance().GetEnemies(), CharacterManager::Instance().GetPlayers());
}

/// <summary>
/// 描画処理
/// </summary>
void Game::Draw() {
	// ------ system ------ 
	GameSpeedManager::Instance().Draw();	// ゲームスピード
	// ------ game system ------
	CharacterManager::Instance().Draw();	// キャラクター描画
	// ------ game ui ------
	UICharaStatus::Instance().Draw();		// キャラクターステータス
	UISkillBox::Instance().Draw();			// スキルボックス
	MapManager::Instance().Draw();			// マップ数、ステージ数
	// ------ game effect ------
}