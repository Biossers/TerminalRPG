#include "../include/Profession.hpp"

#include <iterator>
#include <memory>
#include <stdexcept>

namespace {

// 菜单和三个职业的构造函数共用这份属性配置。
const ProfessionInfo professionTable[] = {
    {"战士", "防御和爆发", {120, 30, 18, 6}},
    {"法师", "魔法伤害和灼烧", {85, 60, 12, 3}},
    {"牧师", "治疗和稳定输出", {100, 50, 14, 4}}
};

} // namespace

const ProfessionInfo& getProfessionInfo(ProfessionChoice profession) {
    // 职业编号从 1 开始，0 表示返回菜单。
    const int number = static_cast<int>(profession);
    if (number < 1 || number > static_cast<int>(std::size(professionTable))) {
        throw std::out_of_range("Invalid profession number");
    }
    return professionTable[number - 1];
}

Warrior::Warrior(const std::string& name)
    : Player(name, getProfessionInfo(ProfessionChoice::Warrior)) {}

const Skill& Warrior::getSkill(std::size_t index) const {
    if (index == 0) {
        return heavyStrike;
    }
    if (index == 1) {
        return ironWall;
    }
    throw std::out_of_range("Invalid skill index");
}

Mage::Mage(const std::string& name)
    : Player(name, getProfessionInfo(ProfessionChoice::Mage)) {}

const Skill& Mage::getSkill(std::size_t index) const {
    if (index == 0) {
        return fireball;
    }
    if (index == 1) {
        return arcaneBlast;
    }
    throw std::out_of_range("Invalid skill index");
}

Priest::Priest(const std::string& name)
    : Player(name, getProfessionInfo(ProfessionChoice::Priest)) {}

const Skill& Priest::getSkill(std::size_t index) const {
    if (index == 0) {
        return healSkill;
    }
    if (index == 1) {
        return smite;
    }
    throw std::out_of_range("Invalid skill index");
}

std::unique_ptr<Player> createPlayer(ProfessionChoice profession, const std::string& name) {
    switch (profession) {
        case ProfessionChoice::Warrior:
            return std::make_unique<Warrior>(name);
        case ProfessionChoice::Mage:
            return std::make_unique<Mage>(name);
        case ProfessionChoice::Priest:
            return std::make_unique<Priest>(name);
        case ProfessionChoice::Back:
            break;
    }
    throw std::invalid_argument("Unknown profession");
}
