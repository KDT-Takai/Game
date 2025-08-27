#pragma once
#include "player.h"

class Player;

// プレイヤーの生成を担当するファクトリークラス
class PlayerFactory
{
private:
	// プレイヤーのデータを格納するテーブル
	static const Player::PlayerData  PlayerTable[];
	// テーブルサイズを入れる用の変数
	static const int PlayerTableSize;

public:

	// プレイヤー生成
	static std::unique_ptr<CharaBody> CreatePlayer(int ID, int level, Pos pos);

};