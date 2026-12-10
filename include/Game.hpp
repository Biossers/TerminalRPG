#pragma once

#include "ConsoleUI.hpp"
#include "SaveManager.hpp"

class Game {
public:
    explicit Game(const std::filesystem::path& saveDirectory);
    void run();

private:
    bool runNewGame();
    bool runLoadGame();

    // 建档成功返回槽号。返回 0 表示放弃，空值表示输入结束。
    std::optional<int> createSave(const SaveData& save) const;

    bool runCampaign(int slot, const SaveData& save);
    std::optional<bool> handleStageVictory(int slot, const SaveData& nextSave) const;

    ConsoleUI ui;
    SaveManager saves;
};
