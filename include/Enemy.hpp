#pragma once

#include "Character.hpp"

#include <array>

enum class EnemyIntent {
    Strike,
    Heavy,
    Guard,
    Flame
};

class Enemy : public Character {
public:
    using Pattern = std::array<EnemyIntent, 4>;

    Enemy(const std::string& name, const Stats& stats, const Pattern& pattern);  // 按关卡设置敌人的属性和行动顺序。

    EnemyIntent planAction(unsigned int round) const;  // 从第 1 回合开始循环查找敌人的行动。

private:
    Pattern pattern;
};
