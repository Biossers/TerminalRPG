#pragma once

#include "GameTypes.hpp"
#include "Skill.hpp"

#include <array>
#include <cstddef>
#include <memory>
#include <string>

struct ProfessionPreview;

enum class CharacterField {
    MaxHP,
    HP,
    MaxMP,
    MP,
    Status,
    StatusRemainRounds,
    Name,
    Attack,
    Defense,
    Shield
};

class Character {
public:
    // 用初始属性创建角色，开场时生命和法力都是满的。
    Character() = default;
    Character(std::string name, const Stats& stats);
    virtual ~Character() = default;

    // 通常先扣护盾，再扣生命。返回实际掉了多少生命。
    int takeDamage(int damage, bool ignoreShield = false);

    // 治疗最多回到满血，返回这次实际回了多少。
    int heal(int amount);

    // 法力够才扣，扣成功返回 true，战斗用它来判断技能能不能放。
    bool spendMana(int amount);

    // 生命还有剩就算活着。
    bool isAlive() const;

    // 新旧护盾取更大的那个。下一次有效行动开始时清掉旧护盾。
    void gainShield(int amount);
    void clearShield();

    // 上灼烧或刷新为两次。结算时直接扣生命，返回实际掉血量。
    void applyBurn(int damage);
    int tickBurn();

protected:
    // 回满生命和法力，同时清掉护盾和灼烧。
    void recover();

private:
    template <CharacterField field>
    friend auto getValue(const Character& character);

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

// 在外面指定想看的字段，就能拿到对应的数字或文字。
template <CharacterField field>
auto getValue(const Character& character) {
    if constexpr (field == CharacterField::MaxHP) {
        return character.maxHp;
    } else if constexpr (field == CharacterField::HP) {
        return character.hp;
    } else if constexpr (field == CharacterField::MaxMP) {
        return character.maxMp;
    } else if constexpr (field == CharacterField::MP) {
        return character.mp;
    } else if constexpr (field == CharacterField::Status) {
        return character.status;
    } else if constexpr (field == CharacterField::Name) {
        return character.name;
    } else if constexpr (field == CharacterField::Attack) {
        return character.attack;
    } else if constexpr (field == CharacterField::Defense) {
        return character.defense;
    } else if constexpr (field == CharacterField::Shield) {
        return character.shield;
    } else {
        static_assert(field == CharacterField::StatusRemainRounds,
                      "Unknown character field");
        return character.statusRemainRounds;
    }
}

class Player : public Character {
public:
    // 取职业名，给角色面板和战斗界面用。
    const char* getProfessionName() const;

    // 下标 0 是第一个技能，下标 1 是第二个。
    const Skill& getSkill(std::size_t index) const;

    // 查看药水剩余瓶数，喝成功时才消耗一瓶。
    int getPotionCount() const;
    int usePotion();

    // 下一关前回满状态，把药水补回两瓶。
    void rest();

protected:
    // 按职业配置装好属性和两个技能。
    Player(std::string name, const ProfessionPreview& profession);

private:
    static constexpr int maxPotions = 2;
    const char* professionName;
    std::array<std::unique_ptr<Skill>, 2> skills;
    int potionCount = maxPotions;
};
