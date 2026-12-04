#pragma once

class RankingManager;

class TitleScene
{
private:

	bool rankingResetConfirm = false;

public:

    bool HandleInput(
        bool leftClickDown,
        RankingManager& rankingManager,
        bool& clickConsumed
    );

    // ƒ^ƒCƒgƒ‹‰æ–Ê‚Ì•`‰æ
    void Draw(
        int backgroundHandle,
        RankingManager& rankingManager
    ) const;
};