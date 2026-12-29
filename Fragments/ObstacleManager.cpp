#include "ObstacleManager.h"
#include"DxLib.h"
#include "CourseManager.h"

#include <string>

// 障害物モデルの読み込み
// 障害物モデルの読み込み
bool ObstacleManager::LoadModel()
{
    if (modelHandle != -1) return true;

    modelHandle = MV1LoadModel(
        "Resource/Obstacle/Fragments_Obstacl.mv1"
    );

    if (modelHandle == -1) return false;

    // モデルの大きさを調整
    MV1SetScale(modelHandle, VGet(0.06f, 0.06f, 0.06f));

    return true;
}


// 障害物モデルの解放
void ObstacleManager::ReleaseModel()
{
    if (modelHandle != -1)
    {
        MV1DeleteModel(modelHandle);
        modelHandle = -1;
    }
}

// 障害物生成関数
void ObstacleManager::SpawnObstacle(
    float courseZ,
    const CourseManager& courseManager)
{
    // 障害物の横方向の配置範囲
    const float minOffset = -7.5f;
    const float maxOffset = 7.5f;

    // ランダムな横方向の位置を決定
    float randomOffset =
        minOffset + GetRand(1500) / 100.0f;

    // 障害物を生成
    Obstacle obstacle;

    // コース上の位置を設定
    obstacle.courseZ = courseZ;
    obstacle.laneOffset = randomOffset;

    // ワールド座標を更新
    obstacle.UpdatePosition(courseManager);

    // 管理リストに追加
    obstacles.push_back(obstacle);
}

// 障害物の自動生成を更新
void ObstacleManager::Update(
    float playerCourseZ,
    const CourseManager& courseManager)
{
    // 次の障害物まで100m以内になったら生成する
    if (playerCourseZ + 100.0f >= nextSpawnZ)
    {
        SpawnObstacle(nextSpawnZ, courseManager);

        // 次の生成位置へ進める
        nextSpawnZ += SPAWN_INTERVAL;
    }
}

// 障害物の生成再開位置を設定
void ObstacleManager::ResetSpawnPosition(float playerCourseZ)
{
    // プレイヤーの100m先から生成を再開する
    nextSpawnZ = playerCourseZ + 100.0f;
}

// プレイヤーの後方に離れた障害物を削除する
void ObstacleManager::RemovePassedObstacles(float playerZ)
{
    // 障害物の個数をint型に変換し、最後のインデックスを求める
    for (int i = static_cast<int>(obstacles.size()) - 1;
        i >= 0;
        i--)
    {
        // プレイヤーの後方に離れた障害物を削除する条件式
        if (obstacles[i].courseZ < playerZ - 5.0f)
        {
            obstacles.erase(obstacles.begin() + i);
        }
    }
}

// 障害物だけを全削除
void ObstacleManager::Clear()
{
    obstacles.clear();
}

// 障害物と生成位置を初期状態に戻す
void ObstacleManager::Reset()
{
    Clear();

    nextSpawnZ = 100.0f;
}

// 管理している障害物の個数を取得する
int ObstacleManager::GetCount() const
{
    return static_cast<int>(obstacles.size());
}

// 指定した番号の障害物を取得する
Obstacle& ObstacleManager::GetObstacle(int index)
{
    return obstacles[index];
}

// 障害物をすべて描画する
void ObstacleManager::DrawAll()
{
    // モデルが読み込まれていない場合は描画しない
    if (modelHandle == -1)
    {
        return;
    }

    for (int i = 0; i < static_cast<int>(obstacles.size()); i++)
    {
		// 一番目の障害物から順番に描画する
        obstacles[i].Draw(modelHandle);
    }
}