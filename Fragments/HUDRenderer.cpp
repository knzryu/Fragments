#include "HUDRenderer.h"

#include "DxLib.h"

#include "Player.h"
#include "PlayerProgress.h"
#include "BossManager.h"
#include "GameState.h"

// 戦闘情報を描画する 
void HUDRenderer::DrawCombatInfo(
    const BossManager& bossManager,
    GameState gameState,
    float shotCooldown
) const
{
    // Playing中だけ射撃クールタイムを表示 
    if (gameState == GameState::Playing)
    {
        if (shotCooldown <= 0.0f)
        {
            DrawString(
                20, 95,
                "SHOT: READY",
                GetColor(0, 255, 0)
            );
        }
        else
        {
            DrawFormatString(
                20, 95,
                GetColor(255, 180, 0),
                "SHOT: %.1f SEC",
                shotCooldown
            );
        }
    }

    // ボスHPバー 
    if (bossManager.IsBossActive())
    {
        int currentHP = bossManager.GetBossHP();
        int maxHP = bossManager.GetBossMaxHP();

        float hpRate = 0.0f;

        if (maxHP > 0)
        {
            hpRate = static_cast<float>(currentHP) / maxHP;
        }

        if (hpRate < 0.0f)
        {
            hpRate = 0.0f;
        }
        else if (hpRate > 1.0f)
        {
            hpRate = 1.0f;
        }

        const int barX = 660;
        const int barY = 75;
        const int barWidth = 600;
        const int barHeight = 26;

        int currentWidth =
            static_cast<int>(barWidth * hpRate);

        // ボス名 
        DrawFormatString(
            barX,
            barY - 25,
            GetColor(255, 255, 255),
            "TITAN-01"
        );

        // HPバーの背景 
        DrawBox(
            barX,
            barY,
            barX + barWidth,
            barY + barHeight,
            GetColor(40, 40, 40),
            TRUE
        );

        // 現在HPのバー 
        if (currentWidth > 0)
        {
            DrawBox(
                barX,
                barY,
                barX + currentWidth,
                barY + barHeight,
                GetColor(220, 35, 45),
                TRUE
            );
        }

        // HPバーの枠線 
        DrawBox(
            barX,
            barY,
            barX + barWidth,
            barY + barHeight,
            GetColor(255, 255, 255),
            FALSE
        );

        // HP数値 
        DrawFormatString(
            barX + barWidth + 15,
            barY,
            GetColor(255, 255, 255),
            "%d / %d",
            currentHP,
            maxHP
        );
    }
}

// プレイヤーのステータス情報を描画する 
void HUDRenderer::DrawStatusInfo(
    const Player& player,
    const PlayerProgress& progress,
    GameState gameState,
    float countdownTimer
) const
{
    // 敵の撃破数 
    DrawFormatString(
        20, 20,
        GetColor(255, 255, 255),
        "Defeated: %d",
        progress.GetDefeatedEnemyCount()
    );

    // 進行距離 
    DrawFormatString(
        220, 20,
        GetColor(255, 255, 255),
        " %.0f M",
        player.GetCourseZ()
    );

    // プレイヤーレベル 
    DrawFormatString(
        20, 45,
        GetColor(0, 255, 255),
        "Level: %d",
        progress.GetPlayerLevel()
    );

    // 経験値 
    DrawFormatString(
        20, 70,
        GetColor(255, 255, 0),
        "EXP: %d / %d",
        progress.GetExperience(),
        progress.GetNextLevelExp()
    );

    // 現在HPと最大HP 
    int currentHP = player.GetHP();
    int maxHP = player.GetMaxHP();

    float hpRate = 0.0f;

    if (maxHP > 0)
    {
        hpRate = static_cast<float>(currentHP) / maxHP;
    }

    // HP割合を0～1に制限 
    if (hpRate < 0.0f)
    {
        hpRate = 0.0f;
    }
    else if (hpRate > 1.0f)
    {
        hpRate = 1.0f;
    }

    const int barX = 20;
    const int barY = 145;
    const int barWidth = 200;
    const int barHeight = 18;

    int currentWidth =
        static_cast<int>(barWidth * hpRate);

    // HPに応じて色を変更 
    int hpColor;

    if (hpRate > 0.6f)
    {
        hpColor = GetColor(40, 220, 100);
    }
    else if (hpRate > 0.3f)
    {
        hpColor = GetColor(255, 200, 40);
    }
    else
    {
        hpColor = GetColor(230, 50, 50);
    }

    // HP表示 
    DrawFormatString(
        barX,
        barY - 22,
        GetColor(255, 255, 255),
        "HP: %d / %d",
        currentHP,
        maxHP
    );

    // HPバーの背景 
    DrawBox(
        barX,
        barY,
        barX + barWidth,
        barY + barHeight,
        GetColor(40, 40, 40),
        TRUE
    );

    // 現在HPのバー 
    if (currentWidth > 0)
    {
        DrawBox(
            barX,
            barY,
            barX + currentWidth,
            barY + barHeight,
            hpColor,
            TRUE
        );
    }

    // HPバーの枠線 
    DrawBox(
        barX,
        barY,
        barX + barWidth,
        barY + barHeight,
        GetColor(255, 255, 255),
        FALSE
    );

    // カウントダウン表示 
    if (gameState == GameState::Countdown)
    {
        const double scale = 6.0;

        const char* countdownText;

        if (countdownTimer > 2.5f)
        {
            countdownText = "3";
        }
        else if (countdownTimer > 1.5f)
        {
            countdownText = "2";
        }
        else if (countdownTimer > 0.5f)
        {
            countdownText = "1";
        }
        else
        {
            countdownText = "GO!";
        }

        int textWidth = GetDrawExtendStringWidth(
            scale,
            countdownText,
            -1
        );

        int textHeight =
            static_cast<int>(GetFontSize() * scale);

        // 現在の描画画面サイズを取得 
        int screenWidth;
        int screenHeight;

        GetDrawScreenSize(&screenWidth, &screenHeight);

        // 画面中央に配置 
        int x = (screenWidth - textWidth) / 2;
        int y = (screenHeight - textHeight) / 2;

        DrawExtendString(
            x,
            y,
            scale,
            scale,
            countdownText,
            GetColor(255, 255, 255)
        );
    }
}