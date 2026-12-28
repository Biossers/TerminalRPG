#pragma once

#include "Player.hpp"

#include <memory>
#include <string>

// 职业编号也写入存档，调整菜单时要保留已有编号。
enum class ProfessionChoice {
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

const ProfessionInfo& getProfessionInfo(ProfessionChoice profession);  // 查找职业名称、特点和初始属性。

class Warrior : public Player {
public:
    Warrior(const std::string& name);  // 创建战士。
    const Skill& getSkill(std::size_t index) const override;  // 按编号返回重击或铁壁。

private:
    HeavyStrike heavyStrike;
    IronWall ironWall;
};

class Mage : public Player {
public:
    Mage(const std::string& name);  // 创建法师。
    const Skill& getSkill(std::size_t index) const override;  // 按编号返回火球术或奥术冲击。

private:
    Fireball fireball;
    ArcaneBlast arcaneBlast;
};

class Priest : public Player {
public:
    Priest(const std::string& name);  // 创建牧师。
    const Skill& getSkill(std::size_t index) const override;  // 按编号返回治疗术或惩戒。

private:
    Heal healSkill;
    Smite smite;
};

std::unique_ptr<Player> createPlayer(ProfessionChoice profession, const std::string& name);  // 按职业和名字创建玩家，供预览、建角和读档使用。
