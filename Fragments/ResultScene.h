#pragma once

#include "ResultData.h"

enum class ResultAction
{
	None,
	Retry,
	ReturnToTitle
};


class ResultScene
{
private:
	ResultData resultData;

	int fontHandle = -1;

public:
	void Initialize(const ResultData& data);

	void Update();

	ResultAction HandleInput(bool leftClickDown) const;

	void Draw();

	void Finalize();

};

