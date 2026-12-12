#pragma once

#include "Player.hpp"

enum class ProfessionChoice {
    Back = 0,
    Warrior,
    Mage,
    Priest
};

inline constexpr int professionCount = static_cast<int>(ProfessionChoice::Priest);

struct ProfessionPreview {
    const char* name;
    const char* style;
    Stats stats;
    SkillKind firstSkill;
    SkillKind secondSkill;
};

// 取职业的初始属性和两项技能，选职业和建角色时共用这份表。
const ProfessionPreview& getProfessionPreview(ProfessionChoice profession);

class Warrior final : public Player {
public:
    explicit Warrior(std::string name);
};

class Mage final : public Player {
public:
    explicit Mage(std::string name);
};

class Priest final : public Player {
public:
    explicit Priest(std::string name);
};
