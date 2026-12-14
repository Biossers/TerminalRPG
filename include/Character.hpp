#pragma once

#include "GameTypes.hpp"

#include <string>

class Character {
public:
    Character(const std::string& name, const Stats& baseStats);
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
    Stats stats;  // 基础属性与战斗中变化的数值分开保存。
    int hp;
    int mp;
    int shield = 0;
    int burnRounds = 0;
    int burnDamage = 0;
};

// 普通攻击和技能共用伤害结算及日志格式。
void dealDamage(const Character& user, Character& target, int damage,
                const std::string& action, BattleLog& log);
