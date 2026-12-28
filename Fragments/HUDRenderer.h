#pragma once

class Player;
class PlayerProgress;
class BossManager;
enum class GameState;

// HUDの描画を管理するクラス 
class HUDRenderer
{
public:

    // 戦闘情報を描画する 
    void DrawCombatInfo(
        const BossManager& bossManager,
        GameState gameState,
        float shotCooldown
    ) const;

    // プレイヤーのステータス情報を描画する 
    void DrawStatusInfo(
        const Player& player,
        const PlayerProgress& progress,
        GameState gameState,
        float countdownTimer
    ) const;
};