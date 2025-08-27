#pragma once
#include "DxLib.h"
#include "define.h"
#include "ScreenBase.h"

class Tittle : public ScreenBase
{
public:

	Tittle() = default;
	virtual ~Tittle() = default;

	void Update() override;
	void Draw() override;
};