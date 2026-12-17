#include "DxLib.h"
#include "ResultScene.h"

//ResultScene.cpp内だけで使用する定数・関数
namespace
{
    // リトライボタンの範囲
    constexpr int RETRY_LEFT = 600;
    constexpr int RETRY_TOP = 825;
    constexpr int RETRY_RIGHT = 855;
    constexpr int RETRY_BOTTOM = 930;

    // タイトルボタンの範囲
    constexpr int TITLE_LEFT = 1065;
    constexpr int TITLE_TOP = 825;
    constexpr int TITLE_RIGHT = 1320;
    constexpr int TITLE_BOTTOM = 930;

    // 座標が矩形の内側にあるか判定する
    bool IsPointInside(
        int x,
        int y,
        int left,
        int top,
        int right,
        int bottom)
    {
        return x >= left && x <= right &&
            y >= top && y <= bottom;
    }
}

// リザルト画面の初期化
void ResultScene::Initialize(const ResultData& data)
{

    // 既にフォントが作成されていたら解放する
    if (fontHandle != -1)
    {
        DeleteFontToHandle(fontHandle);
        fontHandle = -1;
    }

    // 結果データを保存
    resultData = data;

    // フォントを作成
    fontHandle = CreateFontToHandle(
        nullptr,    // フォント名
        48,         // 文字サイズ
        3           // 太さ
    );
}

void ResultScene::Update()
{
    // 現段階では更新処理なし
}

//リザルト画面のボタン入力
ResultAction ResultScene::HandleInput(bool leftClickDown) const
{
    //左クリックされていなければ何もしない
    if (!leftClickDown)
    {
        return ResultAction::None;
    }

    //マウスの座標を取得
    int mouseX, mouseY;
    GetMousePoint(&mouseX, &mouseY);

    // リトライボタン
    if (IsPointInside(
        mouseX,
        mouseY,
        RETRY_LEFT,
        RETRY_TOP,
        RETRY_RIGHT,
        RETRY_BOTTOM))
    {
        return ResultAction::Retry;
    }

    // TITLEボタン
    if (IsPointInside(
        mouseX,
        mouseY,
        TITLE_LEFT,
        TITLE_TOP,
        TITLE_RIGHT,
        TITLE_BOTTOM))
    {
        return ResultAction::ReturnToTitle;
    }

    // どちらのボタンも押されていない
    return ResultAction::None;
}

// リザルト画面の描画
void ResultScene::Draw()
{
    // 背景
    DrawBox(
        0, 0, 1920, 1080,
        GetColor(10, 15, 30),
        TRUE
    );

    // GAME OVER
    DrawStringToHandle(
        862, 217,
        "GAME OVER ",
        GetColor(255, 80, 80),
        fontHandle
    );

    // 結果パネル
    DrawBox(
        375, 315, 1545, 690,
        GetColor(25, 35, 55),
        TRUE
    );

    DrawBox(
        375, 315, 1545, 690,
        GetColor(80, 160, 200),
        FALSE
    );

    // 敵撃破数
    DrawStringToHandle(
        585, 420,
        "撃破数",
        GetColor(150, 200, 230),
        fontHandle
    );

    DrawFormatStringToHandle(
        675, 525,
        GetColor(255, 255, 255),
        fontHandle,
        "%d",
        resultData.defeatedEnemyCount
    );

    // 走行距離
    DrawStringToHandle(
        1125, 420,
        " 距離",
        GetColor(150, 200, 230),
        fontHandle
    );

    DrawFormatStringToHandle(
        1185, 525,
        GetColor(255, 255, 255),
        fontHandle,
        "%.1f M",
        resultData.distance
    );

    // マウス位置
    int mouseX, mouseY;
    GetMousePoint(&mouseX, &mouseY);

    // RETRYボタン
    bool retryHover = IsPointInside(
        mouseX,
        mouseY,
        RETRY_LEFT,
        RETRY_TOP,
        RETRY_RIGHT,
        RETRY_BOTTOM
    );

    DrawBox(
        RETRY_LEFT,
        RETRY_TOP,
        RETRY_RIGHT,
        RETRY_BOTTOM,
        retryHover
        ? GetColor(40, 150, 220)
        : GetColor(20, 80, 150),
        TRUE
    );

    DrawStringToHandle(
        650, 855,
        " RETRY",
        GetColor(255, 255, 255),
        fontHandle
    );

    // TITLEボタン
    bool titleHover = IsPointInside(
        mouseX,
        mouseY,
        TITLE_LEFT,
        TITLE_TOP,
        TITLE_RIGHT,
        TITLE_BOTTOM
    );

    DrawBox(
        TITLE_LEFT,
        TITLE_TOP,
        TITLE_RIGHT,
        TITLE_BOTTOM,
        titleHover
        ? GetColor(40, 150, 220)
        : GetColor(20, 80, 150),
        TRUE
    );

    DrawStringToHandle(
        1120, 855,
        "TITLE",
        GetColor(255, 255, 255),
        fontHandle
    );
}

// リザルト画面の終了処理
void ResultScene::Finalize()
{
    if (fontHandle != -1)
    {
        DeleteFontToHandle(fontHandle);
        fontHandle = -1;
    }
}