#include "../include/Profession.hpp"

#include <array>
#include <utility>

namespace {

// 菜单和三个职业的构造函数共用这份属性及技能配置。
constexpr std::array<ProfessionPreview, professionCount> professionPreviews{{
    {"战士", "防御和爆发", {120, 30, 18, 6}, SkillKind::HeavyStrike, SkillKind::IronWall},
    {"法师", "魔法伤害和灼烧", {85, 60, 12, 3}, SkillKind::Fireball, SkillKind::ArcaneBlast},
    {"牧师", "治疗和稳定输出", {100, 50, 14, 4}, SkillKind::Heal, SkillKind::Smite}
}};

} // namespace

const ProfessionPreview& getProfessionPreview(ProfessionChoice profession) {
    const auto index = static_cast<int>(profession) - 1;
    return professionPreviews.at(index);
}

Warrior::Warrior(std::string name)
    : Player(std::move(name), getProfessionPreview(ProfessionChoice::Warrior)) {}

Mage::Mage(std::string name)
    : Player(std::move(name), getProfessionPreview(ProfessionChoice::Mage)) {}

Priest::Priest(std::string name)
    : Player(std::move(name), getProfessionPreview(ProfessionChoice::Priest)) {}
