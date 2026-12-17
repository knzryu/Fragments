#pragma once

class Player;
class ObstacleManager;
class EnemyManager;
class BossManager;

class PlayerCollisionManager
{
public:

    // プレイヤーと障害物・敵・ボスレーザーの衝突判定 
    // ゲームオーバーになる場合はtrueを返す 
    bool CheckCollision(
        Player& player,
        ObstacleManager& obstacleManager,
        EnemyManager& enemyManager,
        const BossManager& bossManager
    );
};