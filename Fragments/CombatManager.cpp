#include "CombatManager.h"

#include "EnemyManager.h"
#include "BulletManager.h"
#include "PlayerProgress.h"
#include "BossManager.h"
#include "Player.h"
#include "Enemy.h"

#include <cmath>

// クールタイム初期化
void CombatManager::Initialize()
{
    shotTimer = 0.0f;
}

// クールタイム更新
void CombatManager::UpdateCooldown(float deltaTime)
{
    if (shotTimer > 0.0f)
    {
        shotTimer -= deltaTime;

        if (shotTimer < 0.0f)
        {
            shotTimer = 0.0f;
        }
    }
}

// 発射可能か確認
bool CombatManager::CanShot() const
{
    return shotTimer <= 0.0f;
}

// クールタイム開始
void CombatManager::StartCooldown(float cooldown)
{
    shotTimer = cooldown;
}

// 残り時間取得
float CombatManager::GetShotTimer() const
{
    return shotTimer;
}


bool CombatManager::Update(
    EnemyManager& enemyManager,
    BulletManager& bulletManager,
    PlayerProgress& progress,
    BossManager& bossManager,
    Player& player)
{
    bool isLevelUp = false;

    // すべての敵を確認
    for (int e = 0; e < enemyManager.GetCount(); e++)
    {
        Enemy& enemy = enemyManager.GetEnemy(e);

        // 倒された敵は判定しない
        if (enemy.IsDead())
        {
            continue;
        }

        // すべての弾を後ろから確認
        for (int i = bulletManager.GetCount() - 1; i >= 0; i--)
        {
            auto& bullet = bulletManager.GetBullet(i);

            // 無効な弾は判定しない
            if (!bullet.active)
            {
                continue;
            }

            // 敵の当たり判定サイズ
            constexpr float ENEMY_HALF_WIDTH = 0.5f;
            constexpr float ENEMY_HALF_DEPTH = 0.5f;
            constexpr float ENEMY_HEIGHT = 2.0f;

            // 横方向の衝突判定
            float distanceX = std::fabs(
                bullet.laneOffset - enemy.laneOffset
            );

            bool hitX =
                distanceX <= ENEMY_HALF_WIDTH + bullet.size;

            // 奥行き方向の衝突判定
            // 弾が移動した区間と敵の範囲を比較する
            float enemyMinZ =
                enemy.courseZ - ENEMY_HALF_DEPTH - bullet.size;

            float enemyMaxZ =
                enemy.courseZ + ENEMY_HALF_DEPTH + bullet.size;

            bool hitZ =
                bullet.previousCourseZ <= enemyMaxZ &&
                bullet.courseZ >= enemyMinZ;

            // 高さ方向の衝突判定
            bool hitY =
                bullet.y + bullet.size >= enemy.y &&
                bullet.y - bullet.size <= enemy.y + ENEMY_HEIGHT;

            // 3方向すべてが重なっていれば命中
            bool isHit = hitX && hitY && hitZ;

            if (isHit)
            {
                // ダメージを与える前のHP
                int previousHP = enemy.GetHP();

                // ダメージを与える
                enemy.TakeDamage(player.GetAttackPower());

                // 敵を倒した瞬間だけ報酬を与える
                if (previousHP > 0 && enemy.IsDead())
                {

                    int previousLevel = progress.GetPlayerLevel();

                    // 撃破数を増やす
                    progress.AddDefeatedEnemyCount();

                    // 経験値を追加
                    progress.AddExperience(10);

                    // レベルアップを確認
                    if (progress.GetPlayerLevel() > previousLevel)
                    {
                        isLevelUp = true;
                    }
                }


                // 命中した弾を無効化
                bullet.active = false;

                // 敵を倒したら残りの弾との判定を終了
                if (enemy.IsDead())
                {
                    break;
                }
            }
        }
    }


    // ボスとの当たり判定
    if (bossManager.IsBossActive())
    {
        for (int i = bulletManager.GetCount() - 1; i >= 0; i--)
        {
            auto& bullet = bulletManager.GetBullet(i);

            if (!bullet.active)
            {
                continue;
            }

            if (bossManager.ApplyBulletHit(
                bullet.previousCourseZ,
                bullet.courseZ,
                bullet.laneOffset,
                bullet.size,
                player.GetAttackPower()))
            {
                // 命中した弾だけ無効化
                bullet.active = false;
            }
        }
    }

    // 無効な弾を削除
    bulletManager.RemoveInactiveBullets();

    return isLevelUp;
}