#include "DxLib.h"
#include "AbilitySelectScene.h"
#include "Player.h"

//能力選択の入力処理と能力の適用
bool AbilitySelectScene::HandleInput(
	bool leftClickDown,
	Player& player)
{
	//左クリックされていなければ何もしない
	if (!leftClickDown)
	{
		return false;
	}

    int mouseX, mouseY;
    GetMousePoint(&mouseX, &mouseY);

    // 攻撃力UP
    if (mouseX >= 560 && mouseX <= 820 &&
        mouseY >= 430 && mouseY <= 700)
    {
        player.SetAttackPower(
            player.GetAttackPower() + 1
        );
    }
    // 弾サイズUP
    else if (mouseX >= 840 && mouseX <= 1100 &&
        mouseY >= 430 && mouseY <= 700)
    {
        player.SetBulletSize(
            player.GetBulletSize() + 0.3f
        );
    }
    // クールタイム短縮
    else if (mouseX >= 1120 && mouseX <= 1380 &&
        mouseY >= 430 && mouseY <= 700)
    {
        player.SetShotCooldown(
            player.GetShotCooldown() - 0.5f
        );
    }
    else
    {
        // カード以外をクリックした場合は選択終了しない
        return false;
    }

    return true;
}

// 能力選択画面の描画
void AbilitySelectScene::Draw() const
{
    // 選択画面のパネル
    DrawBox(
        480, 250, 1440, 820,
        GetColor(20, 25, 45),
        TRUE
    );

    // パネルの枠線
    DrawBox(
        480, 250, 1440, 820,
        GetColor(80, 160, 200),
        FALSE
    );

    // タイトル
    DrawString(
        800, 320,
        "              LEVEL UP!",
        GetColor(100, 220, 255)
    );

    // ATTACK CARD
    DrawBox(
        560, 430, 820, 700,
        GetColor(100, 45, 55),
        TRUE
    );

    DrawBox(
        560, 430, 820, 700,
        GetColor(220, 90, 100),
        FALSE
    );

    DrawString(
        620, 500,
        "ATTACK",
        GetColor(255, 180, 180)
    );

    DrawString(
        620, 560,
        "POWER +1",
        GetColor(255, 255, 255)
    );

    // BULLET SIZE CARD
    DrawBox(
        840, 430, 1100, 700,
        GetColor(35, 85, 60),
        TRUE
    );

    DrawBox(
        840, 430, 1100, 700,
        GetColor(100, 220, 140),
        FALSE
    );

    DrawString(
        900, 500,
        "BULLET",
        GetColor(160, 255, 190)
    );

    DrawString(
        900, 560,
        "SIZE +0.3",
        GetColor(255, 255, 255)
    );

    // COOLDOWN CARD
    DrawBox(
        1120, 430, 1380, 700,
        GetColor(35, 60, 100),
        TRUE
    );

    DrawBox(
        1120, 430, 1380, 700,
        GetColor(100, 150, 230),
        FALSE
    );

    DrawString(
        1170, 500,
        "COOLDOWN",
        GetColor(170, 210, 255)
    );

    DrawString(
        1170, 560,
        "-0.5 SEC",
        GetColor(255, 255, 255)
    );
}