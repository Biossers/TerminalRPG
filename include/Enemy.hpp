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

    // 用关卡给的属性和四步行动表创建敌人。
    Enemy(const std::string& name, const Stats& stats, const Pattern& pattern);

    // 看这回合要用哪一招。回合从 1 开始，行动表会循环。
    EnemyIntent planAction(unsigned int round) const;

private:
    Pattern pattern;
};
