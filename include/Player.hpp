#pragma once

#include "GameTypes.hpp"
#include "Skill.hpp"

#include <array>
#include <cstddef>
#include <memory>
#include <string>

struct ProfessionPreview;

class Character {
public:
    Character() = default;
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
    const std::string& getStatus() const;
    int getStatusRemainingRounds() const;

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
    std::string status;
    int statusRemainRounds = 0;
    int burnDamage = 0;
};

class Player : public Character {
public:
    const char* getProfessionName() const;
    const Skill& getSkill(std::size_t index) const;
    int getPotionCount() const;
    int usePotion();

    void rest();

protected:
    Player(std::string name, const ProfessionPreview& profession);

private:
    static constexpr int maxPotions = 2;
    const char* professionName;
    std::array<std::unique_ptr<Skill>, 2> skills;
    int potionCount = maxPotions;
};
