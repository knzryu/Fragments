#include "BulletManager.h"
#include "CourseManager.h"

// 弾の初期化 
void BulletManager::Initialize()
{
    Clear();
}



// 弾の生成
void BulletManager::SpawnBullet(
    float courseZ,
    float laneOffset,
    float y,
    float bulletSize,
    const CourseManager& courseManager)
{
    Bullet bullet;

    bullet.courseZ = courseZ;
    bullet.laneOffset = laneOffset;
    bullet.y = y;

    // プレイヤーの現在の弾サイズを設定
    bullet.size = bulletSize;

    bullet.UpdatePosition(courseManager);

    bullets.push_back(bullet);
}

// すべての弾を更新
void BulletManager::UpdateAll(float deltaTime,const CourseManager& courseManager)
{
    for (int i = 0; i < static_cast<int>(bullets.size()); i++)
    {
        bullets[i].Update(deltaTime, courseManager);
    }
}

// すべての弾を描画
void BulletManager::DrawAll()
{
    for (int i = 0; i < static_cast<int>(bullets.size()); i++)
    {
        bullets[i].Draw();
    }
}

// 弾の数を取得 
int BulletManager::GetCount() const
{
    return static_cast<int>(bullets.size());
}

// 弾を取得 
Bullet& BulletManager::GetBullet(int index)
{
    return bullets[index];
}

// 無効な弾を削除
void BulletManager::RemoveInactiveBullets()
{
    for (int i = static_cast<int>(bullets.size()) - 1; i >= 0; i--)
    {
        if (!bullets[i].active)
        {
            bullets.erase(bullets.begin() + i);
        }
    }
}

// プレイヤーから一定距離以上離れた弾を削除
void BulletManager::RemoveOutOfRangeBullets(float playerCourseZ)
{
    // 後ろから順番に確認
    for (int i = static_cast<int>(bullets.size()) - 1; i >= 0; i--)
    {
        // プレイヤーから2000m以上前方に進んだ場合
        if (bullets[i].courseZ > playerCourseZ + 200.0f)
        {
            // 弾を削除
            bullets.erase(bullets.begin() + i);
        }
    }
}

// 弾を全削除
void BulletManager::Clear()
{
    bullets.clear();
}