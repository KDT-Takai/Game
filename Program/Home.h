#pragma once
#include "DxLib.h"
#include "define.h"
#include "ScreenBase.h"

class Home : public ScreenBase
{
public:

	Home() = default;
	virtual ~Home() = default;

	void Update() override;
	void Draw() override;
};