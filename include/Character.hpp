#pragma once

#include "GameTypes.hpp"

#include <string>

class Character {
public:
    Character(std::string name, const Stats& stats);
    virtual ~Character() = default;

    const std::string& getName() const;
    int getMaxHp() const;
    int getHp() const;
    int getMaxMp() const;
    int getMp() const;
    int getAttack() const;
    int getDefense() const;
    int getShield() const;
    int getBurnRounds() const;

    int calculatePhysicalDamage(int power) const;

    // 灼烧绕过护盾。返回实际扣除的生命。
    int takeDamage(int damage, bool ignoreShield = false);

    int heal(int amount);
    bool spendMana(int amount);
    bool isAlive() const;

    // 护盾取较大值，不能叠加。
    void gainShield(int amount);
    void clearShield();

    // 重复施加灼烧时，剩余次数重置为两次。
    void applyBurn(int damage);
    int tickBurn();

protected:
    void recover();

private:
    std::string name;
    int maxHp = 0;
    int hp = 0;
    int maxMp = 0;
    int mp = 0;
    int attack = 0;
    int defense = 0;
    int shield = 0;
    int burnRounds = 0;
    int burnDamage = 0;
};

// 普通攻击和技能共用伤害结算及日志格式。
void dealDamage(const Character& user, Character& target, int damage,
                const char* action, BattleLog& log);
