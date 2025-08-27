#pragma once
#include <memory>
#include <vector>
#include "body.h"
#include "EnemyFactory.h"
#include "CharacterManager.h"

// ゲーム終了次第リザルトへ
#include "ScreenManager.h"
#include "Result.h"

class MapManager {
private:
    MapManager() : currentStage(1), currentMap(1) {}
    ~MapManager() = default;
public:
    MapManager(const MapManager&) = delete;
    MapManager& operator=(const MapManager&) = delete;
    static MapManager& Instance() {
        static MapManager instance;
        return instance;
    }
public:
    // 敵を生成する
    void SpawnEnemies() {
        // 敵リストをクリア（前のマップの敵を消す）
        CharacterManager::Instance().ClearEnemies();
        if (currentStage == 1) {
            if (currentMap == 1) {
                for (int id = 0; id < 4; id++) {
                    CharacterManager::Instance().AddEnemy(
                        EnemyFactory::CreateEnemy(id, 20, Pos(980, 100 * (id + 1)))
                    );
                }
            }
            else if (currentMap == 2) {
                for (int id = 0; id < 4; id++) {
                    CharacterManager::Instance().AddEnemy(
                        EnemyFactory::CreateEnemy(id, 25, Pos(980, 100 * (id + 1)))
                    );
                }
            }
            else if (currentMap == 3) {
                CharacterManager::Instance().AddEnemy(
                    EnemyFactory::CreateEnemy(1, 30, Pos(980, 100))
                );
            }
        }
        else if (currentStage == 2) {
            if (currentMap == 1) {
                for (int id = 0; id < 4; id++) {
                    CharacterManager::Instance().AddEnemy(
                        EnemyFactory::CreateEnemy(id, 20, Pos(980, 100 * (id + 1)))
                    );
                }
            }
            else if (currentMap == 2) {
                for (int id = 0; id < 4; id++) {
                    CharacterManager::Instance().AddEnemy(
                        EnemyFactory::CreateEnemy(id, 25, Pos(980, 100 * (id + 1)))
                    );
                }
            }
            else if (currentMap == 3) {
                CharacterManager::Instance().AddEnemy(
                    EnemyFactory::CreateEnemy(1, 30, Pos(980, 100))
                );
            }
        }
        // Stage2以降も同様に分岐
    }

    // 敵が全滅したら次のマップへ進む
    void UpdateProgress(float deltaTime) {
        if (AllEnemiesDefeated()) {
            currentMap++;
            if (currentMap > 3) { // マップ数を超えたら次のステージへ
                currentStage++;
                currentMap = 1;
                count += deltaTime;
                if (count > 0.5) {
                    count = 0;
                    // すべて削除
                    CharacterManager::Instance().ClearAll();
                    // TODO: 全ステージ終わったらゲームクリア処理
                    ScreenManager::Instance().ChangeScreen<Result>();
                }
            }
            SpawnEnemies();
        }
        else if (AllPlayersDefeated()) {
            currentMap = 1;
            count += Time::Instance().GetDeltaScale();
            if (count > 10) {
                count = 0;
                // すべて削除
                CharacterManager::Instance().ClearAll();
                // TODO: 全ステージ終わったらゲームクリア処理
                ScreenManager::Instance().ChangeScreen<Result>();
            }
        }
    }

    // マップ数
    int GetMap() const { return currentMap; }
    // ステージ数
    int GetStage() const { return currentStage; }
    // ステージ数セット
    int SetStage(int argStageNum) { currentStage = argStageNum; }
    // マップの表示
    void Draw() {
        DrawFormatString(1170, 10, GetColor(WHITE), "%d / 3", GetMap());	// マップ数
        DrawFormatString(1140, 10, GetColor(WHITE), "%d", GetStage());	// ステージ数
    }
    

private:
    int currentStage;
    int currentMap;
    float count; // このカウントはゲーム終了時にいきなり画面がリザルトに行くことを防ぐため

    bool AllEnemiesDefeated() {
        const auto& enemies = CharacterManager::Instance().GetEnemies();
        for (const auto& e : enemies) {
            if (e->CheckHp()) return false;
        }
        return true;
    }
    bool AllPlayersDefeated() {
        const auto& players = CharacterManager::Instance().GetPlayers();
        for (const auto& p : players) {
            if (p->CheckHp()) return false;
        }
        return true;
    }
};