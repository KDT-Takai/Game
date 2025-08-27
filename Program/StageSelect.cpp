#include "StageSelect.h"
#include "ScreenManager.h"
#include "Game.h"

void StageSelect::Update() {
	if (InputManager::Instance().IsGetMouse(MOUSE_INPUT_LEFT))
		ScreenManager::Instance().ChangeScreen<Game>();
}
void StageSelect::Draw() {
	DrawFormatString(10, 10, GetColor(WHITE), "StageSelect");
}