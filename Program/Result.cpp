#include "Result.h"
#include "ScreenManager.h"
#include "Home.h"

void Result::Update() {
	if (InputManager::Instance().IsGetMouse(MOUSE_INPUT_LEFT))
		ScreenManager::Instance().ChangeScreen<Home>();
}
void Result::Draw() {
	DrawFormatString(10, 10, GetColor(WHITE), "Result");
}