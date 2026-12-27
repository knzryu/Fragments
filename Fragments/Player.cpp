#include "Player.h"
#include "DxLib.h"
#include <math.h>

//プレイヤーを3Dの立方体として描画
bool Player::Initialize()
{

    // リソース関連のハンドルを初期化
    modelHandle = -1;
    attachIndex = -1;
    animTotalTime = 0.0f;
    animTime = 0.0f;

    //初期化処理
    x = 0.0f;
    z = 0.0f;
    forwardSpeed = INITIAL_FORWARD_SPEED;
    sideSpeed = INITIAL_SIDE_SPEED;

    // 能力値を初期化
    hp = INITIAL_HP;
    attackPower = INITIAL_ATTACK_POWER;
    bulletSize = INITIAL_BULLET_SIZE;
    shotCooldown = INITIAL_SHOT_COOLDOWN;



    courseZ = 0.0f;
    laneOffset = 0.0f;

    // ダメージ演出を初期化
    invincibleTimer = 0.0f;
    damageEffectTimer = 0.0f;
    damageBlinkVisible = true;

    damageBlinkTimer = 0.0f;

    // 3Dモデルを読み込む
    modelHandle = MV1LoadModel("Models/PlayerModel.mv1");

    if (modelHandle == -1)
    {
        printfDx("PlayerModel.mv1の読み込みに失敗しました");
        return false;
    }

  

    // モデルが持っているアニメーション数を確認
    int animNum = MV1GetAnimNum(modelHandle);


    if (animNum > 0)
    {
        // 先頭のアニメーションをモデルに取り付ける
        attachIndex = MV1AttachAnim(modelHandle, 0, -1, FALSE);

        if (attachIndex != -1)
        {
            // アニメーションの総再生時間を取得
            animTotalTime = MV1GetAttachAnimTotalTime(
                modelHandle,
                attachIndex
            );

            // 最初の姿勢をモデルに反映
            MV1SetAttachAnimTime(
                modelHandle,
                attachIndex,
                animTime
            );
        }
    }
    else
    {
        printfDx("モデルにアニメーションがありません");
    }

	return true;
}

void Player::Reset()
{
    // プレイヤーの位置を初期化
    x = 0.0f;
    z = 0.0f;

    courseZ = 0.0f;
    laneOffset = 0.0f;

    // 移動速度を初期化
    forwardSpeed = INITIAL_FORWARD_SPEED;
    sideSpeed = INITIAL_SIDE_SPEED;
    

    // 能力値を初期化
    hp = INITIAL_HP;
    attackPower = INITIAL_ATTACK_POWER;
    bulletSize = INITIAL_BULLET_SIZE;
    shotCooldown = INITIAL_SHOT_COOLDOWN;

    // アニメーションを最初から再生
    animTime = 0.0f;

    if (modelHandle != -1 && attachIndex != -1)
    {
        MV1SetAttachAnimTime(
            modelHandle,
            attachIndex,
            animTime
        );
    }

    // ダメージ演出・無敵時間を初期化
    invincibleTimer = 0.0f;
    damageEffectTimer = 0.0f;
    damageBlinkTimer = 0.0f;
    damageBlinkVisible = true;
}


//描画
void Player::Draw()
{
    // モデルが正常に読み込まれている場合
    if (modelHandle != -1)
    {
        // コースの進行方向からモデルの向きを計算
        float angle = atan2f(directionX, directionZ);

        // モデルを進行方向に回転
        MV1SetRotationXYZ(
            modelHandle,
            VGet(0.0f, angle, 0.0f)
        );

        // モデルを10分の1に縮小
        MV1SetScale(modelHandle, VGet(0.013f, 0.013f, 0.013f));

        // プレイヤーの座標にモデルを配置
        MV1SetPosition(modelHandle, VGet(x, 0.0f, z));

        // ダメージ点滅中で、表示タイミングの場合だけ描画
        if (damageBlinkVisible)
        {
            MV1DrawModel(modelHandle);
        }
    }
}

//プレイヤーを前進させる関数の定義
//directionX,進行方向のX成分
void Player::MoveForward(float deltaTime)
{
    courseZ += forwardSpeed * deltaTime;
}

// 左移動
void Player::MoveLeft(float deltaTime)
{
    laneOffset -= sideSpeed * deltaTime;
}

// 右移動
void Player::MoveRight(float deltaTime)
{
    laneOffset += sideSpeed * deltaTime;
}
// 前進速度の設定
void Player::SetForwardSpeed(float newSpeed)
{
    forwardSpeed = newSpeed;
}

void Player::SetSideSpeed(float newSpeed)
{
    sideSpeed = newSpeed;
}

//Z座標の取得
float Player::GetZ() const
{
    return z;
}
float Player::GetX() const
{
    return x;
}
void Player::SetX(float newX)
{
    x = newX;
}

void Player::SetZ(float newZ)
{
    z = newZ;
}

float Player::GetCourseZ() const
{
    return courseZ;
}


float Player::GetLaneOffset() const
{
    return laneOffset;
}

void Player::SetLaneOffset(float newOffset)
{
    laneOffset = newOffset;
}


void Player::UpdateCoursePosition(
    const CourseManager& courseManager)
{
    // コース中心の位置を取得
    CoursePoint center =
        courseManager.GetPosition(courseZ);

    // コースの右方向を取得
    CoursePoint right =
        courseManager.GetRight(courseZ);

    // コースの進行方向を取得
    CoursePoint direction =
        courseManager.GetDirection(courseZ);

    // 進行方向を保存
    directionX = direction.x;
    directionZ = direction.z;

    // 横方向のオフセットを反映してワールド座標を計算
    x = center.x + right.x * laneOffset;
    z = center.z + right.z * laneOffset;
}

// HPを取得
int Player::GetHP() const
{
    return hp;
}

// 最大HPを取得
int Player::GetMaxHP() const
{
    return INITIAL_HP;
}

// 攻撃力の取得
int Player::GetAttackPower() const
{
    return attackPower;
}

// 攻撃力の設定
void Player::SetAttackPower(int newPower)
{
    attackPower = newPower;
}

// 弾サイズの取得
float Player::GetBulletSize() const
{
    return bulletSize;
}

// 弾サイズの設定
void Player::SetBulletSize(float newSize)
{
    // 不正なサイズを防ぐ
    if (newSize <= 0.0f)
    {
        return;
    }

    bulletSize = newSize;
}

//射撃クールタイム取得
float Player::GetShotCooldown() const
{
    return shotCooldown;
}

//射撃クールタイムを設定
void Player::SetShotCooldown(float newCooldown)
{
    //最短クールタイムを下回らないようにする
    if (newCooldown < MIN_SHOT_COOLDOWN)
    {
        shotCooldown = MIN_SHOT_COOLDOWN;
        return;
    }

    shotCooldown = newCooldown;
}

void Player::Finalize()
{
    // モデルが読み込まれている場合だけ解放する
    if (modelHandle != -1)
    {
        // アニメーションを解除
        if (attachIndex != -1)
        {
            MV1DetachAnim(modelHandle, attachIndex);
            attachIndex = -1;
        }

        // モデルを解放
        MV1DeleteModel(modelHandle);
        modelHandle = -1;
    }

    // アニメーション情報を初期化
    animTime = 0.0f;
    animTotalTime = 0.0f;
}

void Player::UpdateAnimation(float deltaTime)
{
    // アニメーションが設定されていない場合は終了
    if (attachIndex == -1 || animTotalTime <= 0.0f)
    {
        return;
    }

    // 再生時間を進める
    animTime += deltaTime * 1000.0f * animSpeed;

    // 総再生時間を超えたらループさせる
    if (animTime >= animTotalTime)
    {
        animTime -= animTotalTime;
    }

    // 新しい再生時間をモデルに反映
    MV1SetAttachAnimTime(
        modelHandle,
        attachIndex,
        animTime
    );
}

// ダメージを受ける
void Player::TakeDamage(int damage)
{
    // 無敵中、または不正なダメージなら受け付けない
    if (IsInvincible() || damage <= 0 || hp <= 0)
    {
        return;
    }

    // HPを減らす
    hp -= damage;

    // HPが0未満にならないようにする
    if (hp < 0)
    {
        hp = 0;
    }

    // 無敵時間を開始
    invincibleTimer = INVINCIBLE_DURATION;

    // 点滅演出を開始
    damageEffectTimer = INVINCIBLE_DURATION;
    damageBlinkTimer = 0.0f;
    damageBlinkVisible = true;
}

// 無敵状態か取得
bool Player::IsInvincible() const
{
    return invincibleTimer > 0.0f;
}

// ダメージ演出の更新
void Player::UpdateDamageEffect(float deltaTime)
{
    // 無敵時間を更新
    if (invincibleTimer > 0.0f)
    {
        invincibleTimer -= deltaTime;

        if (invincibleTimer < 0.0f)
        {
            invincibleTimer = 0.0f;
        }
    }

    // ダメージ演出の時間を更新
    if (damageEffectTimer > 0.0f)
    {
        damageEffectTimer -= deltaTime;

        // 0.1秒ごとに表示状態を切り替える
        constexpr float BLINK_INTERVAL = 0.1f;

        damageBlinkTimer += deltaTime;

        while (damageBlinkTimer >= BLINK_INTERVAL)
        {
            damageBlinkTimer -= BLINK_INTERVAL;
            damageBlinkVisible = !damageBlinkVisible;
        }

        // 演出終了
        if (damageEffectTimer <= 0.0f)
        {
            damageEffectTimer = 0.0f;
            damageBlinkTimer = 0.0f;
            damageBlinkVisible = true;
        }
    }
}