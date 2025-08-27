#pragma once
#include "DxLib.h"
#include "define.h"
#include "ScreenBase.h"

class StageSelect : public ScreenBase
{
public:

	StageSelect() = default;
	virtual ~StageSelect() = default;

	void Update() override;
	void Draw() override;
};