#pragma once

#include "Character.hpp"
#include "Skill.hpp"

#include <cstddef>
#include <string>

struct ProfessionInfo;

class Player : public Character {
public:
    const std::string& getProfessionName() const;
    // 每个职业有两个固定技能，返回成员对象的引用，避免复制。
    virtual const Skill& getSkill(std::size_t index) const = 0;
    int getPotionCount() const;
    int usePotion();

    void rest();

protected:
    Player(const std::string& name, const ProfessionInfo& profession);

private:
    static constexpr int maxPotions = 2;
    std::string professionName;
    int potionCount = maxPotions;
};
