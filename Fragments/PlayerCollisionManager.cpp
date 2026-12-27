#include "PlayerCollisionManager.h"

#include "Player.h"
#include "ObstacleManager.h"
#include "EnemyManager.h"
#include "BossManager.h"
#include "Obstacle.h"
#include "Enemy.h"
#include "Collision.h"

#include "DxLib.h"

// プレイヤーと障害物・敵・ボスレーザーの衝突判定 
bool PlayerCollisionManager::CheckCollision(
    Player& player,
    ObstacleManager& obstacleManager,
    EnemyManager& enemyManager,
    const BossManager& bossManager)
{
    // プレイヤーの当たり判定範囲 
    float playerMinX = player.GetX() - 0.5f;
    float playerMaxX = player.GetX() + 0.5f;

    float playerMinY = 0.0f;
    float playerMaxY = 2.0f;

    float playerMinZ = player.GetZ() - 0.5f;
    float playerMaxZ = player.GetZ() + 0.5f;

    // ---------------------------------
    // 障害物との衝突判定 
    // ---------------------------------

    for (int i = 0; i < obstacleManager.GetCount(); i++)
    {
        Obstacle& obstacle = obstacleManager.GetObstacle(i);

        bool isColliding = IsCollidingAABB(
            playerMinX, playerMaxX,
            playerMinY, playerMaxY,
            playerMinZ, playerMaxZ,
            obstacle.minX, obstacle.maxX,
            obstacle.minY, obstacle.maxY,
            obstacle.minZ, obstacle.maxZ
        );

        if (isColliding)
        {
            return true;
        }
    }

    // ---------------------------------
    // 敵との衝突判定 
    // ---------------------------------

    for (int i = 0; i < enemyManager.GetCount(); i++)
    {
        Enemy& enemy = enemyManager.GetEnemy(i);

        // 倒されている敵は無視 
        if (enemy.IsDead())
        {
            continue;
        }

        // 敵の当たり判定範囲 
        float enemyMinX = enemy.x - 0.5f;
        float enemyMaxX = enemy.x + 0.5f;

        float enemyMinY = enemy.y + 1.0f;
        float enemyMaxY = enemy.y + 3.0f;

        float enemyMinZ = enemy.z - 0.5f;
        float enemyMaxZ = enemy.z + 0.5f;

        bool isColliding = IsCollidingAABB(
            playerMinX, playerMaxX,
            playerMinY, playerMaxY,
            playerMinZ, playerMaxZ,
            enemyMinX, enemyMaxX,
            enemyMinY, enemyMaxY,
            enemyMinZ, enemyMaxZ
        );

        if (isColliding)
        {
            // プレイヤーに1ダメージ 
            player.TakeDamage(1);

            // HPが0になったらゲームオーバー 
            if (player.GetHP() <= 0)
            {
                return true;
            }
        }
    }

    // ---------------------------------
    // ボスのレーザーとの衝突判定 
    // ---------------------------------

    bool isLaserHit = bossManager.IsPlayerHitByLaser(
        VGet(playerMinX, playerMinY, playerMinZ),
        VGet(playerMaxX, playerMaxY, playerMaxZ)
    );

    if (isLaserHit)
    {
        // プレイヤーに1ダメージ
        player.TakeDamage(1);

        // HPが0になったらゲームオーバー
        if (player.GetHP() <= 0)
        {
            return true;
        }
    }

    return false;
}