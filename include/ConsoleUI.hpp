#pragma once

#include "SaveManager.hpp"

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
    ConsoleUI();
    ~ConsoleUI();
    ConsoleUI(const ConsoleUI&) = delete;
    ConsoleUI& operator=(const ConsoleUI&) = delete;

    // 读取成功时写入引用参数，输入结束时返回 false。
    bool readMainMenuChoice(MainMenuChoice& result) const;
    bool readSaveSlotChoice(int lastSlot, int& slot) const;
    void showSaveSlots(const SaveSlots& slots) const;

    bool readProfessionChoice(ProfessionChoice& result) const;
    bool confirmProfession(ProfessionChoice profession, bool& confirmed) const;
    bool readCharacterName(std::string& result) const;

    void showCharacterSummary(const std::string& name, ProfessionChoice profession) const;
    void showInstructions() const;

    void showBattleState(int stageNumber, const char* stageName, unsigned int round,
                         const Player& player, const Enemy& enemy, EnemyIntent intent,
                         const BattleLog& log) const;

    void showBattleSummary(const BattleLog& log) const;
    void showCharacterDetails(const Player& player, const Enemy& enemy) const;

    bool readBattleAction(const Player& player, BattleAction& result) const;

    bool readStageChoice(StageChoice& result) const;
    bool readSaveRetry(bool& retry) const;
    void showMessage(const std::string& message) const;

private:
    bool readChoice(const char* prompt, int maxChoice, int& result) const;
    std::string healthBar(const Player& player) const;
    bool colorEnabled = false;
    unsigned long previousOutputMode = 0;
};
