#pragma once

#include "Player.hpp"

#include <memory>
#include <string>

// 职业编号也写入存档，调整菜单时要保留已有编号。
enum class ProfessionChoice {
    Back = 0,
    Warrior = 1,
    Mage = 2,
    Priest = 3
};

inline constexpr int professionCount = static_cast<int>(ProfessionChoice::Priest);

struct ProfessionInfo {
    std::string name;
    std::string style;
    Stats stats;
};

// 职业列表和角色构造函数共用初始属性。
const ProfessionInfo& getProfessionInfo(ProfessionChoice profession);

class Warrior final : public Player {
public:
    Warrior(const std::string& name);
    const Skill& getSkill(std::size_t index) const override;

private:
    HeavyStrike heavyStrike;
    IronWall ironWall;
};

class Mage final : public Player {
public:
    Mage(const std::string& name);
    const Skill& getSkill(std::size_t index) const override;

private:
    Fireball fireball;
    ArcaneBlast arcaneBlast;
};

class Priest final : public Player {
public:
    Priest(const std::string& name);
    const Skill& getSkill(std::size_t index) const override;

private:
    Heal healSkill;
    Smite smite;
};

// 职业预览、新建角色和读档共用相同的创建过程。
std::unique_ptr<Player> createPlayer(ProfessionChoice profession, const std::string& name);
