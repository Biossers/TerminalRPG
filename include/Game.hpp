#pragma once

#include "ConsoleUI.hpp"
#include "SaveManager.hpp"

class Player;

class Game {
public:
    // 创建游戏，存档放在传入的目录里。
    explicit Game(const std::filesystem::path& saveDirectory);

    // 显示主菜单，一直运行到玩家退出或输入结束。
    void run();

private:
    // 选职业、取名字，建档成功后才能开始第一关。
    bool runNewGame();

    // 选一个已有存档，恢复角色后从记录的关卡开打。
    bool runLoadGame();

    // 建档成功返回槽号。返回 0 表示放弃，空值表示输入结束。
    std::optional<int> createSave(const SaveData& save) const;

    // 从指定关卡往下打，返回 false 表示输入结束。
    bool runCampaign(Player& player, int slot, const SaveData& save);

    // 普通关获胜后处理继续、存档和返回。空值表示输入结束。
    std::optional<bool> handleStageVictory(int slot, const SaveData& nextSave) const;

    ConsoleUI ui;
    SaveManager saves;
};
