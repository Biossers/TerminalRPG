#pragma once

#include <string>
#include <vector>

class Character;
class ConsoleUI;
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

enum class BattleResult {
    Victory,
    Defeat,
    Retreated,
    InputEnded
};

class Battle {
public:
    explicit Battle(const ConsoleUI& ui);
    BattleResult run(int stageNumber, const std::string& stageName, Player& player,
                     Enemy& enemy);  // 进行一场战斗并返回结果。

private:
    enum class TurnResult { Acted, Retreated, InputEnded };

    TurnResult takePlayerAction(Player& player, Enemy& enemy);  // 处理玩家的选择，行动失败时允许重选。
    void takeEnemyAction(EnemyIntent intent, Enemy& enemy, Player& player);  // 让敌人按本回合的意图行动。
    void finishTurn(Character& character);  // 在行动结束后结算灼烧伤害。
    void addMessage(const std::string& message);  // 按行添加战斗记录，只保留最近六条。

    const ConsoleUI& ui;  // 共用 Game 的界面，界面对象的生命周期要长于战斗对象。
    static constexpr int maxEntries = 6;
    std::vector<std::string> messages;
};
