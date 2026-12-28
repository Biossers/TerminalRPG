#pragma once

#include "ConsoleUI.hpp"
#include "SaveManager.hpp"

class Game {
public:

    Game();  // 设置存档目录和关卡总数。
    void run();  // 显示主菜单并处理玩家的选择。

private:
    bool runNewGame();  // 创建角色并保存，成功后进入第一关。
    int chooseAndSaveSlot(const SaveData& save);  // 选槽保存，成功返回槽号，取消返回 0，输入结束返回 -1。
    bool runLoadGame();  // 选择存档并从记录的关卡继续。

    bool runCampaign(SaveData save);  // 从指定关卡开始闯关，处理战斗结果和关间选择。

    ConsoleUI ui;
    SaveManager saves;
};
