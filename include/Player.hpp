#pragma once

#include "Character.hpp"
#include "Skill.hpp"

#include <cstddef>
#include <string>

struct ProfessionInfo;

class Player : public Character {
public:
    const std::string& getProfessionName() const;  // 返回玩家的职业名。
    virtual const Skill& getSkill(std::size_t index) const = 0;  // 按 0 或 1 返回对应技能的引用，避免复制。
    int getPotionCount() const;  // 返回剩余药水数量。
    int usePotion();  // 尝试喝药，返回实际恢复的生命值。

    void rest();  // 回满生命和法力，清除临时状态并补足药水。

protected:
    Player(const std::string& name, const ProfessionInfo& profession);  // 按职业设置玩家的名字和初始属性。

private:
    static constexpr int maxPotions = 2;
    std::string professionName;
    int potionCount = maxPotions;
};
