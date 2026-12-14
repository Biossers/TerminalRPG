#pragma once

#include "ConsoleUI.hpp"
#include "SaveManager.hpp"

class Game {
public:
    explicit Game(const std::string& saveDirectory);
    void run();

private:
    bool runNewGame();
    bool startNewCampaign(const SaveData& save);
    bool runLoadGame();

    bool runCampaign(int slot, const SaveData& save);
    enum class StageResult { Continue, BackToMenu, InputEnded };
    StageResult handleStageVictory(int slot, const SaveData& nextSave) const;

    ConsoleUI ui;
    SaveManager saves;
};
