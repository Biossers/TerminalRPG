#pragma once

#include "SaveManager.hpp"

#include <optional>
#include <string>

class BattleLog;
class Enemy;
class Player;
enum class EnemyIntent;

enum class MainMenuChoice {
    Exit = 0,
    NewSave,
    Load,
    Instructions
};

enum class StageChoice {
    Back = 0,
    Continue,
    Save,
    SaveAs
};

enum class BattleAction {
    Quit = 0,
    Attack,
    FirstSkill,
    SecondSkill,
    Defend,
    Potion,
    Inspect
};

class ConsoleUI {
public:
    // 打开终端颜色。终端不支持颜色时，直接用普通文字显示。
    ConsoleUI();
    ~ConsoleUI();
    ConsoleUI(const ConsoleUI&) = delete;
    ConsoleUI& operator=(const ConsoleUI&) = delete;

    // read 开头的接口负责收输入。输入结束时返回空值。
    // 读取主菜单和存档槽位的编号，槽位选 0 表示返回。
    std::optional<MainMenuChoice> readMainMenuChoice() const;
    std::optional<int> readSaveSlotChoice(int lastSlot) const;
    void showSaveSlots(const SaveSlots& slots) const;

    // 读玩家选的职业，再让玩家确认或返回。名字会去掉首尾空白。
    std::optional<ProfessionChoice> readProfessionChoice() const;
    std::optional<bool> confirmProfession(ProfessionChoice profession) const;
    std::optional<std::string> readCharacterName() const;

    // 显示刚选好的角色和游戏的基本操作。
    void showCharacterSummary(const std::string& name, ProfessionChoice profession) const;
    void showInstructions() const;

    // 打印当前关卡、双方状态、敌人意图和最近几条行动。
    void showBattleState(int stageNumber, const char* stageName, unsigned int round,
                         const Player& player, const Enemy& enemy, EnemyIntent intent,
                         const BattleLog& log) const;

    // 结算时从最新一条开始打印最近行动。
    void showBattleSummary(const BattleLog& log) const;
    void showCharacterDetails(const Player& player, const Enemy& enemy) const;

    // 返回玩家选的行动，交给战斗模块处理。
    std::optional<BattleAction> readBattleAction(const Player& player) const;

    // 问玩家要继续、更新当前档、另存到新槽，还是直接返回。
    std::optional<StageChoice> readStageChoice() const;

    // 建档失败后，询问玩家要重试还是返回。
    std::optional<bool> readSaveRetry() const;
    void showMessage(const std::string& message) const;

private:
    // 按整行读数字，超出菜单范围就让玩家重输。
    std::optional<int> readChoice(const char* prompt, int maxChoice) const;
    std::string healthBar(const Player& player) const;
    bool colorEnabled = false;
    unsigned long previousOutputMode = 0;
};
