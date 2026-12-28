#include "DxLib.h"
#include <vector>
#include"Player.h"
#include"Obstacle.h"
#include"Collision.h"
#include"Enemy.h"
#include"Bullet.h"
#include"ObstacleManager.h"
#include "GameManager.h"
#include <cstdio>
#include <math.h>
#include "Spline.h"
#include "CourseManager.h"
#include <algorithm>
#include "PlayerController.h"
#include "Camera.h"
#include "ResultScene.h"
#include "BossManager.h"
#include "RankingManager.h"
#include "AbilitySelectScene.h"
#include "TitleScene.h"
#include "PlayerCollisionManager.h"
#include "CourseRenderer.h"
#include "HUDRenderer.h"

// カウントダウン時間
constexpr float COUNTDOWN_DURATION = 3.5f;

// ゲームの状態をリセットする関数
void ResetGame(
    GameManager& gameManager,
    PlayerController& playerController,
    BossManager& bossManager,
    const CourseManager& courseManager,
    float& nextObstacleZ,
    bool& isHazardWaiting,
    float& bossDefeatedCourseZ,
    int& previousTime,
    float& countdownTimer,
    GameState nextState)
{
    //ゲーム全体を初期状態に戻す
    gameManager.ResetRun(courseManager);

    // ボスの状態を初期化
    bossManager.Reset();

    // ボス撃破後の待機状態を初期化
    isHazardWaiting = false;

    // ボス撃破時の距離を初期化
    bossDefeatedCourseZ = 0.0f;

    // 遷移先に応じてカウントダウンを設定 
    if (nextState == GameState::Countdown)
    {
        countdownTimer = COUNTDOWN_DURATION;
    }
    else
    {
        countdownTimer = 0.0f;
    }

    // 遷移先のゲーム状態を設定 
    gameManager.SetGameState(nextState);

    // ダッシュの状態を初期化
    playerController.Reset();

    // 次の障害物の生成位置を初期化
    nextObstacleZ = 100.0f;


    //
    previousTime = GetNowCount();
}


// マウスの前フレームの入力状態
int previousMouseInput = 0;



int WINAPI WinMain(
    HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow)
{
    //window表示
    ChangeWindowMode(TRUE);
    SetGraphMode(1920, 1080, 32);

    //Dxlib初期化
    if (DxLib_Init() == -1)
    {
        return -1;
    }


    //----------------------------------------------------------
    //タイトル背景画像の読み込み
    int titleBackgroundHandle = LoadGraph("Resource/Texture/TitleBackground.png");

    if (titleBackgroundHandle == -1)
    {
        MessageBox(
            NULL,
            "Title Background Load Failed",
            "Error",
            MB_OK
        );

        DxLib_End();
        return -1;
    }


    //----------------------------------------------------------
    // Skyboxモデルの読み込み
    int skyboxHandle = MV1LoadModel("Resource/Sky/SkyBox.mv1");

    if (skyboxHandle == -1)
    {
        MessageBox(NULL, "Skybox Load Failed",
            "Error", MB_OK);

        DeleteGraph(titleBackgroundHandle);

        DxLib_End();
        return -1;
    }

    // テクスチャの読み込み
    int skyboxTexture = LoadGraph("Resource/Sky/Tx.png");

    if (skyboxTexture == -1)
    {
        MessageBox(NULL, "Skybox Texture Load Failed",
            "Error", MB_OK);

        MV1DeleteModel(skyboxHandle);
        DeleteGraph(titleBackgroundHandle);

        DxLib_End();
        return -1;
    }

    // テクスチャをモデルに割り当て
    MV1SetTextureGraphHandle(
        skyboxHandle,
        0,
        skyboxTexture,
        FALSE
    );

    // マテリアル設定
    //Diffuse（拡散反射）
    MV1SetMaterialDifColor(
        skyboxHandle, 0,
        GetColorF(1.0, 1.0, 1.0, 1.0)
    );
    /*
    //Specular（鏡面反射）
    MV1SetMaterialSpcColor(
        skyboxHandle, 0,
        GetColorF(0, 0, 0, 1)
    );

    //Emissive (自己発光）
    MV1SetMaterialEmiColor(
        skyboxHandle, 0,
        GetColorF(1, 1, 1, 1)
    );

    //Ambient (環境反射）
    MV1SetMaterialAmbColor(
        skyboxHandle, 0,
        GetColorF(0, 0, 0, 1)
    );

    //SpecularPower (鏡面反射の強さ）
    MV1SetMaterialSpcPower(
        skyboxHandle, 0, 0.0f
    );*/
   

    // SkyBoxのスケール設定
    MV1SetScale(
        skyboxHandle,
        VGet(0.001f, 0.001f, 0.0015f)
    );


    // SkyBoxのメッシュ数を取得
    int meshNum = MV1GetMeshNum(skyboxHandle);

    // すべてのメッシュで裏面カリングを無効にする
    for (int i = 0; i < meshNum; i++)
    {
        MV1SetMeshBackCulling(skyboxHandle, i, FALSE);
    }


    //Zバッファを使用しない
    // Skyboxの奥行き判定を無効化
    MV1SetUseZBuffer(skyboxHandle, FALSE);

    // Skyboxの奥行き情報を書き込まない
    MV1SetWriteZBuffer(skyboxHandle, FALSE);

    //---------------------------------------------------------


    // マウスカーソルを表示
    SetMouseDispFlag(TRUE);

    // 3Dの奥行き判定を有効にする
    SetUseZBuffer3D(TRUE);
    SetWriteZBuffer3D(TRUE);

    // カメラに映す奥行きの範囲
    SetCameraNearFar(0.1f, 2000.0f);


    //コースの管理
    CourseManager courseManager;

    courseManager.Initialize();

    CourseRenderer courseRenderer;

    HUDRenderer hudRenderer;

    // リザルト
    ResultScene resultScene;

    //タイトル画面
    TitleScene titleScene;

    //能力選択
    AbilitySelectScene abilitySelectScene;

    //プレイヤーの移動
    GameManager gameManager;

    //ゲーム全体の初期化
    if(!gameManager.Initialize(courseManager))
    {
        MessageBox(
            NULL,
            "GameManager Initialization Failed",
            "Error",
            MB_OK
        );

        // 初期化途中のリソースを解放
        gameManager.Finalize();

        // 先に読み込んだリソースを解放
        DeleteGraph(titleBackgroundHandle);
        DeleteGraph(skyboxTexture);
        MV1DeleteModel(skyboxHandle);

        DxLib_End();
        return -1;
    }

    RankingManager rankingManager;

    rankingManager.Initialize();


    //プレイヤークラスを参照
    Player& player = gameManager.GetPlayer();

    //プレイヤーの成長・進行状況を参照
    PlayerProgress& progress = gameManager.GetPlayerProgress();

    //障害物管理オブジェクトを参照
    ObstacleManager& obstacleManager = gameManager.GetObstacleManager();
    // 障害物モデルを読み込む
    if (!obstacleManager.LoadModel())
    {
        MessageBox(
            NULL,
            "Obstacle Model Load Failed",
            "Error",
            MB_OK
        );

        // GameManagerが所有するリソースを解放
        gameManager.Finalize();

        // タイトル・Skyboxのリソースを解放
        DeleteGraph(titleBackgroundHandle);
        DeleteGraph(skyboxTexture);
        MV1DeleteModel(skyboxHandle);

        DxLib_End();
        return -1;
    }


    // EnemyManagerを取得
    EnemyManager& enemyManager = gameManager.GetEnemyManager();

    // BossManagerを生成
    BossManager bossManager;
    
    // 敵モデルを読み込む
    if (!enemyManager.LoadModel())
    {
        MessageBox(
            NULL,
            "Enemy Model Load Failed",
            "Error",
            MB_OK
        );

        gameManager.Finalize();

        DeleteGraph(titleBackgroundHandle);
        DeleteGraph(skyboxTexture);
        MV1DeleteModel(skyboxHandle);

        DxLib_End();
        return -1;
    }

    // ボスモデルを読み込む
    if (!bossManager.LoadModel())
    {
        MessageBox(
            NULL,
            "Boss Model Load Failed",
            "Error",
            MB_OK
        );

        // BossManagerのリソースを解放
        bossManager.ReleaseModel();

        // GameManagerが所有するリソースを解放
        gameManager.Finalize();

        DeleteGraph(titleBackgroundHandle);
        DeleteGraph(skyboxTexture);
        MV1DeleteModel(skyboxHandle);

        DxLib_End();
        return -1;
    }

	// BulletManagerを取得 
    BulletManager& bulletManager = gameManager.GetBulletManager();

    PlayerController playerController;

    PlayerCollisionManager playerCollisionManager;

    Camera camera;
    
    
    int previousTime = GetNowCount();

    // カウントダウンの残り時間
    float countdownTimer = 0.0f;


    //障害物の生成感覚
    float obstacleSpacing = 50.0f;
    //障害物初期生成位置
    float nextObstacleZ =100.0f;
    // ボス撃破後の敵・障害物の再開管理
    bool isHazardWaiting = false;

    // ボス撃破時のプレイヤー進行距離
    float bossDefeatedCourseZ = 0.0f;


    //Windowsから送られてくるメッセージを処理するためのDx関数
    while (ProcessMessage() == 0)
    {
        if (CheckHitKey(KEY_INPUT_ESCAPE))
        {
            break;
        }
        // 経過時間を計算する（秒）
        int currentTime = GetNowCount();
        float deltaTime = (currentTime - previousTime) / 1000.0f;
        previousTime = currentTime;

        // フレーム落ち時に極端な移動が起きないよう制限する
        if (deltaTime > 0.05f)
        {
            deltaTime = 0.05f;
        }
        
        // カウントダウン中
        if (gameManager.GetGameState() == GameState::Countdown)
        {
            countdownTimer -= deltaTime;

            // カメラを更新
            camera.Update(player, courseManager);

            // カウントダウン終了
            if (countdownTimer <= 0.0f)
            {
                countdownTimer = 0.0f;
                gameManager.SetGameState(GameState::Playing);
            }
        }

        if (gameManager.GetGameState() == GameState::Playing)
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
                obstacleManager.Reset();
            }

            // NormalからWarningに切り替わった瞬間
            if (previousPhase == BossPhase::Normal &&
                currentPhase == BossPhase::Warning)
            {
                // 敵をすべて削除
                enemyManager.Clear();

                // 障害物をすべて削除
                obstacleManager.Reset();
            }


            // プレイヤーの入力・左右移動
            playerController.Update(player, deltaTime);

            // プレイヤーの進行位置に合わせてコースを追加生成
            courseManager.UpdateCourse(player.GetCourseZ());

            // プレイヤーの進行位置に合わせて古い制御点を削除 
            courseManager.RemoveOldPoints(player.GetCourseZ());

			// ボス戦中もPlayerは前進
            bool canMoveForward = true;
                

            gameManager.Update(
                deltaTime,
                courseManager,
                canMoveForward
            );
            // ボス撃破後、30m進んだら敵と障害物の生成を再開
            if (isHazardWaiting &&
                player.GetCourseZ() >= bossDefeatedCourseZ + 30.0f)
            {
                isHazardWaiting = false;

                // 敵の生成位置をリセット
                enemyManager.ResetSpawnPosition(player.GetCourseZ());

                // 障害物の生成位置をリセット
                nextObstacleZ = player.GetCourseZ() + 100.0f;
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


            //毎フレーム、アニメーションの時間を進める
            player.UpdateAnimation(deltaTime);

            // ダメージ演出・無敵時間を更新
            player.UpdateDamageEffect(deltaTime);

            // プレイヤーの後方にある障害物を削除する
            obstacleManager.RemovePassedObstacles(player.GetCourseZ());


            // 通常ラン中、かつボス撃破後の待機が終了している場合だけ障害物を生成する
            if (bossManager.GetPhase() == BossPhase::Normal &&
                !isHazardWaiting)
            {
                // 次の障害物まで100m以内になったら生成する
                if (player.GetCourseZ() + 100.0f >= nextObstacleZ)
                {
                    obstacleManager.SpawnObstacle(
                        nextObstacleZ,
                        courseManager
                    );

                    nextObstacleZ += obstacleSpacing;
                }
            }

            // カメラを設定
            camera.Update(player, courseManager);
        }
        


        // マウスのボタン状態を取得
        int mouseInput = GetMouseInput();

        //左クリックを押した瞬間だけ true
        bool leftClickDown = (
            mouseInput & MOUSE_INPUT_LEFT) != 0 &&
            (previousMouseInput & MOUSE_INPUT_LEFT) == 0;


        bool clickConsumed = false;

        // タイトル画面の入力処理
        if (gameManager.GetGameState() == GameState::Title)
        {
            if (titleScene.HandleInput(
                leftClickDown,
                rankingManager,
                clickConsumed))
            {
                // ゲーム開始時の初期化はmain.cppが担当する
                ResetGame(
                    gameManager,
                    playerController,
                    bossManager,
                    courseManager,
                    nextObstacleZ,
                    isHazardWaiting,
                    bossDefeatedCourseZ,
                    previousTime,
					countdownTimer,
                    GameState::Countdown
                );
            }
        }

        // リザルト画面のボタン入力
        if (gameManager.GetGameState() == GameState::Result && leftClickDown)
        {
            // ResultSceneに入力判定を依頼
            ResultAction action = resultScene.HandleInput(leftClickDown);

            // RETRYボタン
            if (action == ResultAction::Retry)
            {
                // コースを初期状態に戻す
                courseManager.Initialize();

                // ゲーム全体をリセットして再開
                ResetGame(
                    gameManager,
                    playerController,
                    bossManager,
                    courseManager,
                    nextObstacleZ,
                    isHazardWaiting,
                    bossDefeatedCourseZ,
                    previousTime,
					countdownTimer,
                    GameState::Countdown
                );

                clickConsumed = true;
            }

            // TITLEボタン
            else if (action == ResultAction::ReturnToTitle)
            {
                // コースを初期状態に戻す
                courseManager.Initialize();

                // ゲーム全体をリセットしてタイトルへ戻る
                ResetGame(
                    gameManager,
                    playerController,
                    bossManager,
                    courseManager,
                    nextObstacleZ,
                    isHazardWaiting,
                    bossDefeatedCourseZ,
                    previousTime,
                    countdownTimer,
                    GameState::Title
                );

                //クリック入力
                clickConsumed = true;
            }
        }

      
        
        //能力選択画面（いずれ分離する予定）
        if (gameManager.GetGameState() == GameState::AbilitySelect && leftClickDown)
        {
            
            //選択した能力選択を適用
            if (abilitySelectScene.HandleInput(leftClickDown, player))
            {
                //能力選択画面終了
                gameManager.SetGameState(GameState::Playing);

                //選択クリックを射撃に適用させない
                clickConsumed = true;
            }
        }

        //これでボタンを押しっぱなしにしている間、何度も能力を選んでしまうことを防ぐ
        previousMouseInput = mouseInput;

        if (gameManager.GetGameState() == GameState::Playing)
        {
            // GameManagerに弾の更新と戦闘処理を依頼
            bool isLevelUp = gameManager.UpdateBulletsAndCombat(
                deltaTime,
                courseManager,
                bossManager
            );

            //レベルアップしたら能力選択画面へ
            if (isLevelUp)
            {
                gameManager.SetGameState(GameState::AbilitySelect);
            }
        }

        //障害物との衝突判定
        // プレイヤーの衝突判定
        if (gameManager.GetGameState() == GameState::Playing)
        {
            if (playerCollisionManager.CheckCollision(
                player,
                obstacleManager,
                enemyManager,
                bossManager))
            {
                gameManager.SetGameState(GameState::GameOver);
            }
        }
        
        // GameOverからResultへ遷移
        if (gameManager.GetGameState() == GameState::GameOver)
        {
            // リザルトデータを取得
            const ResultData& result = gameManager.GetResultData();

            // ランキングに登録
            rankingManager.AddRecord(result);

            // リザルト画面を初期化
            resultScene.Initialize(result);

            // リザルト画面へ移行
            gameManager.SetGameState(GameState::Result);
        }
       
        // 画面を消去する
        ClearDrawScreen();


        if (gameManager.GetGameState() == GameState::Title)
        {
            titleScene.Draw(
                titleBackgroundHandle,
                rankingManager
            );  
        }
        else if (gameManager.GetGameState() == GameState::Result)
        {
            // リザルト画面描画
            resultScene.Draw();
        }

        else
        {
            //ゲーム画面の描画処理
            //---------------------------------------


            // SkyBoxの描画
            // SkyBoxをカメラ位置に追従させる
            MV1SetPosition(skyboxHandle, camera.GetPosition());

            // SkyBoxはライティングの影響を受けない
            SetUseLighting(FALSE);

            // SkyBoxを描画
            MV1DrawModel(skyboxHandle);

            // ライティングを元に戻す
            SetUseLighting(TRUE);


            //---------------------------------------


            //これでMain.cppは前進処理の詳細を知らなくても、GameManagerに更新を依頼できる。
            //3Dオブジェクト
            gameManager.Draw();
            //障害物を配置
            obstacleManager.DrawAll();
            

            // Playing中の射撃処理
            if (gameManager.GetGameState() == GameState::Playing)
            {
                // START・RETRYで使用されていないクリックだけ射撃に使う
                if (leftClickDown && !clickConsumed)
                {
                    gameManager.TryShot(courseManager);
                }
            }
            
            // 戦闘情報を描画 
            hudRenderer.DrawCombatInfo(
                bossManager,
                gameManager.GetGameState(),
                gameManager.GetShotCooldown()
            );

            // 道路を描画
            courseRenderer.Draw(
                courseManager,
                player.GetCourseZ()
            );
            //道路描画の後に
            //ボスの描画
            bossManager.Draw();
            // 弾描画
            bulletManager.DrawAll();


            // プレイヤーのステータス情報を描画
            hudRenderer.DrawStatusInfo(
                player,
                progress,
                gameManager.GetGameState(),
                countdownTimer
            );
            
            //能力選択画面の描画
            if (gameManager.GetGameState() == GameState::AbilitySelect)
            {
                abilitySelectScene.Draw();
            }
        }

        // 描画結果を画面に反映
        ScreenFlip();

    }
    
    //ゲーム終了時のリソース解放
    //読み込んだ(メモリ）を解放
    //ResultSceneのフォントを解放
    resultScene.Finalize();

    //BossManagerのモデル・レーザーテクスチャを解放
    bossManager.ReleaseModel();

    //GameManagerが所有するリソースを解放
    gameManager.Finalize();

    // タイトル 背景画像
    DeleteGraph(titleBackgroundHandle);

    //SkyBoxのテクスチャ
    DeleteGraph(skyboxTexture);

    //SkyBoxモデル
    MV1DeleteModel(skyboxHandle);

    

    DxLib_End();

    return 0;
}
