#pragma once

#include "ConsoleUI.hpp"
#include "SaveManager.hpp"

class Game {
public:

    Game();
    void run();

private:
    bool runNewGame();
    // 保存成功返回槽号，取消返回 0，输入结束返回 -1。
    int chooseAndSaveSlot(const SaveData& save);
    bool runLoadGame();

    bool runCampaign(SaveData save);

    ConsoleUI ui;
    SaveManager saves;
};
