#pragma once
#include "DxLib.h"
#include "define.h"
#include "ScreenBase.h"

class Result : public ScreenBase
{
public:

	Result() = default;
	virtual ~Result() = default;

	void Update() override;
	void Draw() override;
};