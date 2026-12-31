#pragma once

#include "Player.h"
#include "ObstacleManager.h"
#include "PlayerProgress.h"
#include "EnemyManager.h"
#include "BulletManager.h"
#include "CombatManager.h"
#include "GameState.h"
#include "ResultData.h"

//前方宣言 
class CourseManager;
class BossManager;

class GameManager
{
private:

	//ゲームの更新
	void Update(float deltaTime, const CourseManager& courseManager);

	//タイトルステート
	GameState gameState = GameState::Title;

	//プレイヤーオブジェクト
	Player player;

	//プレイヤーの成長・進行状況管理
	PlayerProgress playerProgress;

	//障害物管理
	ObstacleManager obstacleManager;

	//敵の管理
	EnemyManager enemyManager;

	//弾管理
	BulletManager bulletManager;

	// 戦闘管理
	CombatManager combatManager;

	//リザルト画面に渡すデータ
	ResultData resultData;

	//ランの経過時間
	float survivalTime = 0.0f;

	// ゲームオーバー処理が完了したか
	bool resultInitialized = false;

	// ボス撃破後の敵・障害物の生成待機状態
	bool isHazardWaiting = false;

	// ボス撃破時のプレイヤー進行距離
	float bossDefeatedCourseZ = 0.0f;

public:
	//ゲームの初期化
	bool Initialize(const CourseManager& courseManager);

	// ゲーム内リソースの解放
	void Finalize();

	// ゲーム進行全体の更新
	void UpdateGameplay(
		float deltaTime,
		CourseManager& courseManager,
		BossManager& bossManager
	);

	//ゲーム全体のリセット
	void ResetRun(const CourseManager& courseManager);

	// ゲーム状態を取得
	GameState GetGameState() const;

	// ゲーム状態を変更
	void SetGameState(GameState state);

	//ゲームの描画
	void Draw();

	//プレイヤーオブジェクトへの参照を返す関数
	Player& GetPlayer();

	//プレイヤーの成長・進行状況を取得
	PlayerProgress& GetPlayerProgress();

	//障害物オブジェクトへの参照を返す
	ObstacleManager& GetObstacleManager();

	//Enemymanagerを取得
	EnemyManager& GetEnemyManager();

	//BulletManagerを取得　
	BulletManager& GetBulletManager();

	// 弾の更新と戦闘処理を実行
	bool UpdateBulletsAndCombat(
		float deltaTime,
		const CourseManager& courseManager,
		BossManager& bossManager
	);

	//リザルトデータを取得
	const ResultData& GetResultData() const;

	// 射撃を試みる
	bool TryShot(const CourseManager& courseManager);

	// 射撃クールタイムの残り時間を取得
	float GetShotCooldown() const;

	//ゲームオーバー時の結果を保存
	void CreateResult();

};