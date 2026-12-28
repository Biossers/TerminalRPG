#pragma once

#include <string>

class BattleLog;
class Character;
class ConsoleUI;
class Enemy;
class Player;
enum class EnemyIntent;

enum class BattleResult {
    Victory,
    Defeat,
    Retreated,
    InputEnded
};

class Battle {
public:
    // 打完一场战斗，返回胜利、战败或撤退。输入结束时返回 InputEnded。
    BattleResult run(int stageNumber, const std::string& stageName, Player& player,
                     Enemy& enemy, const ConsoleUI& ui) const;

private:
    enum class TurnResult { Acted, Retreated, InputEnded };

    TurnResult takePlayerAction(Player& player, Enemy& enemy,
                                const ConsoleUI& ui, BattleLog& log) const;
    void takeEnemyAction(EnemyIntent intent, Enemy& enemy,Player& player, BattleLog& log) const;
    void finishTurn(Character& character, BattleLog& log) const;
};
