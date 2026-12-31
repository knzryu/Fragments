#include "GameManager.h"
#include "CourseManager.h"
#include "BossManager.h"

//ゲームの初期化
bool GameManager::Initialize(const CourseManager& courseManager)
{
	//プレイヤーの初期化
	if (!player.Initialize())
	{
		return false;
	}

	combatManager.Initialize();

	// 初期配置の敵を生成
	enemyManager.Initialize(courseManager);

	bulletManager.Initialize();

	// リザルト関連データを初期化
	survivalTime = 0.0f;
	resultData = ResultData{};
	resultInitialized = false;

	isHazardWaiting = false;
	bossDefeatedCourseZ = 0.0f;

	return true;
}


// ゲームの更新
void GameManager::Update(
	float deltaTime,
	const CourseManager& courseManager)
{
	// クールタイムを更新
	combatManager.UpdateCooldown(deltaTime);

	//生存時間を加算
	survivalTime += deltaTime;

	player.MoveForward(deltaTime);

	// コース上の位置からワールド座標を計算
	player.UpdateCoursePosition(courseManager);
}

// ゲーム進行全体の更新
void GameManager::UpdateGameplay(
	float deltaTime,
	CourseManager& courseManager,
	BossManager& bossManager)
{
	// 更新前のボス進行状態を保存
	BossPhase previousPhase = bossManager.GetPhase();

	// ボスの出現・アニメーションを更新
	bossManager.Update(
		player.GetCourseZ(),
		deltaTime,
		courseManager
	);

	// 更新後のボス進行状態を取得
	BossPhase currentPhase = bossManager.GetPhase();

	// ボス撃破によってBattleからNormalに戻った瞬間
	if (previousPhase == BossPhase::Battle &&
		currentPhase == BossPhase::Normal)
	{
		isHazardWaiting = true;

		// 撃破時のプレイヤー位置を記録
		bossDefeatedCourseZ = player.GetCourseZ();

		// 敵と障害物を削除
		enemyManager.Clear();
		obstacleManager.Clear();
	}

	// NormalからWarningに切り替わった瞬間
	if (previousPhase == BossPhase::Normal &&
		currentPhase == BossPhase::Warning)
	{
		enemyManager.Clear();
		obstacleManager.Clear();
	}

	// プレイヤーの進行位置に合わせてコースを更新
	courseManager.UpdateCourse(player.GetCourseZ());

	// 古い制御点を削除
	courseManager.RemoveOldPoints(player.GetCourseZ());

	// プレイヤーを前進させる
	Update(deltaTime, courseManager);

	// ボス撃破後、30m進んだら敵と障害物の生成を再開
	if (isHazardWaiting &&
		player.GetCourseZ() >= bossDefeatedCourseZ + 30.0f)
	{
		isHazardWaiting = false;

		enemyManager.ResetSpawnPosition(player.GetCourseZ());
		obstacleManager.ResetSpawnPosition(player.GetCourseZ());
	}

	// 通常ラン中だけ敵を自動生成する
	if (bossManager.GetPhase() == BossPhase::Normal &&
		!isHazardWaiting)
	{
		enemyManager.Update(
			player.GetCourseZ(),
			courseManager
		);
	}

	// プレイヤーアニメーションを更新
	player.UpdateAnimation(deltaTime);

	// ダメージ演出・無敵時間を更新
	player.UpdateDamageEffect(deltaTime);

	// プレイヤーの後方にある障害物を削除
	obstacleManager.RemovePassedObstacles(player.GetCourseZ());

	// 通常ラン中だけ障害物を自動生成する
	if (bossManager.GetPhase() == BossPhase::Normal &&
		!isHazardWaiting)
	{
		obstacleManager.Update(
			player.GetCourseZ(),
			courseManager
		);
	}
}

//ゲームの描画
void GameManager::Draw()
{
	player.Draw();
	enemyManager.DrawAll();
}

Player& GameManager::GetPlayer()
{
	return player;
}

GameState GameManager::GetGameState() const
{
	return gameState;
}

void GameManager::SetGameState(GameState state)
{
	//GameOverに初めて遷移するときだけ結果を保存
	if (state == GameState::GameOver && gameState != GameState::GameOver && !resultInitialized)
	{
		CreateResult();
	}
	gameState = state;
}

void GameManager::CreateResult()
{
	// 走行距離
	resultData.distance = player.GetCourseZ();

	// 敵の撃破数
	resultData.defeatedEnemyCount =
		playerProgress.GetDefeatedEnemyCount();

	// 生存時間
	resultData.survivalTime = survivalTime;

	// 結果保存済みにする
	resultInitialized = true;
}

// リザルトデータを取得
const ResultData& GameManager::GetResultData() const
{
	return resultData;
}

// プレイヤーの成長・進行状況を取得
PlayerProgress& GameManager::GetPlayerProgress()
{
	return playerProgress;
}

//障害物
ObstacleManager& GameManager::GetObstacleManager()
{
	return obstacleManager;
}

// EnemyManagerを取得
EnemyManager& GameManager::GetEnemyManager()
{
	return enemyManager;
}

// BulletManagerを取得　
BulletManager& GameManager::GetBulletManager()
{
	return bulletManager;
}



// 戦闘処理を実行
bool GameManager::UpdateBulletsAndCombat(
	float deltaTime,
	const CourseManager& courseManager,
	BossManager& bossManager)
{
	// 1. すべての弾を更新
	bulletManager.UpdateAll(deltaTime, courseManager);

	// 2. 弾と敵の当たり判定・ダメージ処理
	bool isLevelUp = combatManager.Update(
		enemyManager,
		bulletManager,
		playerProgress,
		bossManager,
		player
	);

	// 3.倒された敵・通過した敵を削除
	enemyManager.RemoveInactiveEnemies(player.GetCourseZ());

	// 4. プレイヤーから200m以上前方に進んだ弾を削除
	bulletManager.RemoveOutOfRangeBullets(player.GetCourseZ());

	return isLevelUp;
}

//gameManagerにリセット処理もまかせた
//ゲーム全体をリセット新しいランの状態に戻す
void GameManager::ResetRun(const CourseManager& courseManager)
{
	//プレイヤーを初期状態に戻す
	player.Reset();

	playerProgress.Reset();

	combatManager.Initialize();

	//障害物を全て削除
	obstacleManager.Reset();

	//敵を全て削除
	enemyManager.Initialize(courseManager);

	//弾を全て削除 
	bulletManager.Initialize();

	// ボス撃破後の待機状態を初期化
	isHazardWaiting = false;

	// ボス撃破時の距離を初期化
	bossDefeatedCourseZ = 0.0f;

	// リザルト関連データを初期化
	survivalTime = 0.0f;
	resultData = ResultData{};
	resultInitialized = false;
}

// 弾の発射要求
bool GameManager::TryShot(const CourseManager& courseManager)
{
	// 発射できない場合は終了
	if (!combatManager.CanShot())
	{
		return false;
	}

	// 弾を生成
	bulletManager.SpawnBullet(
		player.GetCourseZ() + 1.0f,
		player.GetLaneOffset(),
		2.0f,// ← ここが弾の高さ
		player.GetBulletSize(),
		courseManager
	);

	// クールタイム開始
	combatManager.StartCooldown(player.GetShotCooldown());

	return true;
}

// クールタイム取得
float GameManager::GetShotCooldown() const
{
	return combatManager.GetShotTimer();
}

// ゲーム内リソースの解放
void GameManager::Finalize()
{
	// プレイヤーモデルを解放
	player.Finalize();

	// 敵モデルを解放
	enemyManager.ReleaseModel();

	// 障害物モデルを解放
	obstacleManager.ReleaseModel();
}