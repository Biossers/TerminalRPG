#pragma once

class ConsoleUI;
class Enemy;
class Player;

enum class BattleResult {
    Victory,
    Defeat,
    Retreated,
    InputEnded
};

class Battle {
public:
    // 打完一场战斗，返回胜利、战败或撤退。输入结束时返回 InputEnded。
    BattleResult run(int stageNumber, const char* stageName, Player& player,
                     Enemy& enemy, const ConsoleUI& ui) const;
};
