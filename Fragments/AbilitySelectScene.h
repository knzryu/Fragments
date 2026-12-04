#pragma once

class Player;

class AbilitySelectScene
{
public:
	//能力選択の入力処理と能力の適用
	//能力が選択されたら true　を返す
	bool HandleInput(bool leftClickDown, Player& player);

	//能力選択画面の描画
	void Draw() const;
};