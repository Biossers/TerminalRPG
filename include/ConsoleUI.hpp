#pragma once

#include "SaveManager.hpp"

#include <string>
#include <vector>

class BattleLog;
class Character;
class Enemy;
class Player;
enum class EnemyIntent;

enum class BattleAction {
    InputEnded = -1,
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
    // 数字菜单直接返回选项。0 是玩家的选择，-1 表示输入已结束。
    int mainMenu() const;
    void showInstructions() const;

    int professionMenu() const;
    int confirmProfession(const Player& preview) const;
    std::string readCharacterName() const;
    void showCharacterSummary(const std::string& name, ProfessionChoice profession) const;

    BattleAction battleMenu(const Player& player) const;
    void showBattleState(int stageNumber, const std::string& stageName, unsigned int round,
                         const Player& player, const Enemy& enemy, EnemyIntent intent,
                         const BattleLog& log) const;
    void showBattleSummary(const BattleLog& log) const;
    void showCharacterDetails(const Character& character) const;

    int stageMenu() const;
    void showSaveSlots(const std::vector<SaveSlot>& slots) const;
    int readSaveSlot() const;
    int confirmOverwrite(int slot, const SaveData& data) const;
    int saveRetryMenu() const;
    void showMessage(const std::string& message) const;

private:
    void showSaveSlot(int slot, const SaveData& data) const;
    int readChoice(const std::string& prompt, int maxChoice) const;
    std::string healthBar(const Player& player) const;
    std::string statusText(const Character& character) const;
    std::string describeIntent(EnemyIntent intent) const;
    void printBattleEntries(const std::vector<std::string>& entries, const std::string& title) const;
};
