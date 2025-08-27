#include "Home.h"
#include "ScreenManager.h"
#include "StageSelect.h"

void Home::Update() {
	if (InputManager::Instance().IsGetMouse(MOUSE_INPUT_LEFT))
		ScreenManager::Instance().ChangeScreen<StageSelect>();
}
void Home::Draw() {
	DrawFormatString(10, 10, GetColor(WHITE), "Home");
}