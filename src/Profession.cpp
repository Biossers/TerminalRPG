#include "../include/Profession.hpp"

#include <array>
#include <memory>
#include <stdexcept>
#include <utility>

namespace {

// 菜单和三个职业的构造函数共用这份属性配置。
constexpr std::array<ProfessionPreview, professionCount> professionPreviews{{
    {"战士", "防御和爆发", {120, 30, 18, 6}},
    {"法师", "魔法伤害和灼烧", {85, 60, 12, 3}},
    {"牧师", "治疗和稳定输出", {100, 50, 14, 4}}
}};

} // namespace

const ProfessionPreview& getProfessionPreview(ProfessionChoice profession) {
    const auto index = static_cast<int>(profession) - 1;
    return professionPreviews.at(index);
}

Warrior::Warrior(std::string name)
    : Player(std::move(name), getProfessionPreview(ProfessionChoice::Warrior),
             std::make_unique<HeavyStrike>(), std::make_unique<IronWall>()) {}

Mage::Mage(std::string name)
    : Player(std::move(name), getProfessionPreview(ProfessionChoice::Mage),
             std::make_unique<Fireball>(), std::make_unique<ArcaneBlast>()) {}

Priest::Priest(std::string name)
    : Player(std::move(name), getProfessionPreview(ProfessionChoice::Priest),
             std::make_unique<Heal>(), std::make_unique<Smite>()) {}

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
