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
    ConsoleUI();
    ~ConsoleUI();
    ConsoleUI(const ConsoleUI&) = delete;
    ConsoleUI& operator=(const ConsoleUI&) = delete;

    // 输入结束时，读取接口返回空值。
    std::optional<MainMenuChoice> readMainMenuChoice() const;
    std::optional<int> readSaveSlotChoice(int lastSlot) const;
    void showSaveSlots(const SaveSlots& slots) const;

    std::optional<ProfessionChoice> readProfessionChoice() const;
    std::optional<bool> confirmProfession(ProfessionChoice profession) const;
    std::optional<std::string> readCharacterName() const;

    void showCharacterSummary(const std::string& name, ProfessionChoice profession) const;
    void showInstructions() const;

    void showBattleState(int stageNumber, const char* stageName, unsigned int round,
                         const Player& player, const Enemy& enemy, EnemyIntent intent,
                         const BattleLog& log) const;

    void showBattleSummary(const BattleLog& log) const;
    void showCharacterDetails(const Player& player, const Enemy& enemy) const;

    std::optional<BattleAction> readBattleAction(const Player& player) const;

    std::optional<StageChoice> readStageChoice() const;
    std::optional<bool> readSaveRetry() const;
    void showMessage(const std::string& message) const;

private:
    std::optional<int> readChoice(const char* prompt, int maxChoice) const;
    std::string healthBar(const Player& player) const;
    bool colorEnabled = false;
    unsigned long previousOutputMode = 0;
};
