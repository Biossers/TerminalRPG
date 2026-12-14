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
};

// 职业列表和角色构造函数共用初始属性。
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

// 职业预览、新建角色和读档共用相同的创建过程。
std::unique_ptr<Player> createPlayer(ProfessionChoice profession, const std::string& name);
