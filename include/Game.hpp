#pragma once

#include "ConsoleUI.hpp"
#include "SaveManager.hpp"

class Game {
public:

    Game();
    void run();

private:
    bool runNewGame();
    bool showSaveSlots() const;
    int chooseNewGameSlot(bool& overwrite) const;
    bool startNewCampaign(int slot, bool overwrite, const SaveData& save);
    bool runLoadGame();

    bool runCampaign(int slot, const SaveData& save);
    enum class StageResult { Continue, BackToMenu, InputEnded };
    StageResult handleStageVictory(int slot, const SaveData& nextSave) const;

    ConsoleUI ui;
    SaveManager saves;
};
