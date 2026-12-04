#include "DxLib.h"
#include "TitleScene.h"
#include "RankingManager.h"
#include <vector>

//タイトル画面入力処理
bool TitleScene::HandleInput(
    bool leftClickDown,
    RankingManager& rankingManager,
    bool& clickConsumed)
{
    // 左クリックされていなければ何もしない
    if (!leftClickDown)
    {
        return false;
    }

    int mouseX, mouseY;
    GetMousePoint(&mouseX, &mouseY);

    // リセット確認中
    if (rankingResetConfirm)
    {
        // YESボタン
        if (mouseX >= 1570 && mouseX <= 1680 &&
            mouseY >= 970 && mouseY <= 1020)
        {
            rankingManager.Clear();
            rankingResetConfirm = false;
        }
        // NOボタン
        else if (mouseX >= 1710 && mouseX <= 1820 &&
            mouseY >= 970 && mouseY <= 1020)
        {
            rankingResetConfirm = false;
        }

        // 確認中のクリックをSTARTや射撃に使わせない
        clickConsumed = true;
    }
    else
    {
        // RESET RANKINGボタン
        if (mouseX >= 1660 && mouseX <= 1850 &&
            mouseY >= 970 && mouseY <= 1020)
        {
            rankingResetConfirm = true;
            clickConsumed = true;
        }
        // STARTボタン
        else if (mouseX >= 810 && mouseX <= 1110 &&
            mouseY >= 775 && mouseY <= 875)
        {
            clickConsumed = true;
            return true;
        }
    }

    return false;
}

// タイトル画面の描画
void TitleScene::Draw(
    int backgroundHandle,
    RankingManager& rankingManager) const
{
    // 背景画像
    DrawExtendGraph(
        0, 0, 1920, 1080,
        backgroundHandle,
        TRUE
    );

    // STARTボタンの範囲
    const int buttonLeft = 810;
    const int buttonTop = 775;
    const int buttonRight = 1110;
    const int buttonBottom = 875;

    // マウス位置
    int mouseX, mouseY;
    GetMousePoint(&mouseX, &mouseY);

    // ボタン上にマウスがあるか
    bool isMouseOverButton =
        mouseX >= buttonLeft && mouseX <= buttonRight &&
        mouseY >= buttonTop && mouseY <= buttonBottom;

    // ボタンの色を変更
    int buttonColor = isMouseOverButton
        ? GetColor(40, 150, 220)
        : GetColor(20, 80, 150);

    // STARTボタン描画
    DrawBox(
        buttonLeft, buttonTop,
        buttonRight, buttonBottom,
        buttonColor,
        TRUE
    );

    // START文字
    DrawExtendString(
        925, 815,
        1.1f, 1.1f,
        " START",
        GetColor(255, 255, 255)
    );

    // RANKINGパネル
    DrawBox(
        1370, 620, 1890, 1050,
        GetColor(15, 25, 45),
        TRUE
    );

    DrawBox(
        1370, 620, 1890, 1050,
        GetColor(80, 160, 200),
        FALSE
    );

    // ランキングタイトル
    DrawString(
        1540, 645,
        "  TOP 5 RANKING",
        GetColor(100, 220, 255)
    );

    // 列の見出し
    DrawString(1395, 700, "RANK", GetColor(150, 200, 230));
    DrawString(1470, 700, "ENEMY", GetColor(150, 200, 230));
    DrawString(1555, 700, "DISTANCE", GetColor(150, 200, 230));
    DrawString(1770, 700, "SCORE", GetColor(150, 200, 230));

    // ランキングデータを取得
    const std::vector<RankingRecord>& rankingRecords =
        rankingManager.GetRecords();

    // ランキングを表示
    for (int i = 0; i < static_cast<int>(rankingRecords.size()); i++)
    {
        const RankingRecord& record = rankingRecords[i];

        int drawY = 750 + i * 42;

        // 順位
        DrawFormatString(
            1420, drawY,
            GetColor(255, 220, 100),
            "%d", i + 1
        );

        // 敵撃破数
        DrawFormatString(
            1490, drawY,
            GetColor(255, 255, 255),
            "%d", record.defeatedEnemyCount
        );

        // 走行距離
        DrawFormatString(
            1580, drawY,
            GetColor(255, 255, 255),
            "%.1f M", record.distance
        );

        // スコア
        DrawFormatString(
            1780, drawY,
            GetColor(100, 255, 180),
            "%d", record.score
        );
    }

    // ランキングリセット確認
    if (rankingResetConfirm)
    {
        DrawString(
            1410, 925,
            "CLEAR ALL RANKING?",
            GetColor(255, 100, 100)
        );

        // YESボタンのホバー判定
        bool yesHover =
            mouseX >= 1570 && mouseX <= 1680 &&
            mouseY >= 970 && mouseY <= 1020;

        DrawBox(
            1570, 970, 1680, 1020,
            yesHover
            ? GetColor(220, 60, 60)
            : GetColor(150, 40, 40),
            TRUE
        );

        DrawString(
            1605, 986,
            " YES",
            GetColor(255, 255, 255)
        );

        // NOボタンのホバー判定
        bool noHover =
            mouseX >= 1710 && mouseX <= 1820 &&
            mouseY >= 970 && mouseY <= 1020;

        DrawBox(
            1710, 970, 1820, 1020,
            noHover
            ? GetColor(70, 120, 180)
            : GetColor(40, 70, 110),
            TRUE
        );

        DrawString(
            1750, 986,
            "NO ",
            GetColor(255, 255, 255)
        );
    }
    else
    {
        // リセットボタンのホバー判定
        bool resetHover =
            mouseX >= 1660 && mouseX <= 1850 &&
            mouseY >= 970 && mouseY <= 1020;

        DrawBox(
            1660, 970, 1850, 1020,
            resetHover
            ? GetColor(180, 60, 60)
            : GetColor(100, 35, 45),
            TRUE
        );

        DrawString(
            1680, 986,
            "  RESET BUTTON",
            GetColor(255, 255, 255)
        );
    }
}