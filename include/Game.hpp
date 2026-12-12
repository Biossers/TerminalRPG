#pragma once

#include "ConsoleUI.hpp"
#include "SaveManager.hpp"

class Game {
public:
    explicit Game(const std::string& saveDirectory);
    void run();

private:
    bool runNewGame();
    bool runLoadGame();

    // 输入结束时返回 false；槽号为 0 表示玩家放弃建档。
    bool createSave(const SaveData& save, int& slot) const;

    bool runCampaign(int slot, const SaveData& save);
    enum class StageResult { Continue, BackToMenu, InputEnded };
    StageResult handleStageVictory(int slot, const SaveData& nextSave) const;

    ConsoleUI ui;
    SaveManager saves;
};
