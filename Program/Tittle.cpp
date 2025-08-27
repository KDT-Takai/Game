#include "Tittle.h"
#include "ScreenManager.h"
#include "Home.h"

void Tittle::Update() { 
	if(InputManager::Instance().IsGetMouse(MOUSE_INPUT_LEFT)) 
	ScreenManager::Instance().ChangeScreen<Home>();
}
void Tittle::Draw() {
	DrawFormatString(10,10,GetColor(WHITE),"Title");
}