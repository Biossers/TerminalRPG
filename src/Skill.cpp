#include "../include/Skill.hpp"

#include "../include/Player.hpp"

#include <algorithm>
#include <array>
#include <stdexcept>
#include <string>

namespace {

constexpr std::array<SkillInfo, 6> skillInfo{{
    {"重击", "造成较高的物理伤害。", 8, TargetType::Enemy},
    {"铁壁", "获得 28 点临时护盾。", 6, TargetType::Self},
    {"火球术", "造成魔法伤害，并施加两次灼烧。", 10, TargetType::Enemy},
    {"奥术冲击", "造成 30 点魔法伤害。", 8, TargetType::Enemy},
    {"治疗术", "恢复最多 38 点生命。", 10, TargetType::Self},
    {"惩戒", "造成 25 点魔法伤害。", 8, TargetType::Enemy}
}};

class DamageSkill final : public Skill {
public:
    DamageSkill(SkillKind kind, int power, bool physical)
        : Skill(kind), power(power), physical(physical) {}

    void apply(Character& user, Character& target, BattleLog& log) const override {
        const int damage = physical
            ? physicalDamage(getValue<CharacterField::Attack>(user) + power, target)
            : power;
        dealDamage(user, target, damage, getInfo().name, log);
    }

private:
    int power;
    bool physical;
};

class IronWall final : public Skill {
public:
    IronWall() : Skill(SkillKind::IronWall) {}

    void apply(Character&, Character& target, BattleLog& log) const override {
        target.gainShield(28);
        log.add("铁壁生效，获得 28 点护盾。");
    }
};

class Fireball final : public Skill {
public:
    Fireball() : Skill(SkillKind::Fireball) {}

    void apply(Character& user, Character& target, BattleLog& log) const override {
        dealDamage(user, target, 22, getInfo().name, log);
        if (target.isAlive()) {
            target.applyBurn(6);
            log.add(getValue<CharacterField::Name>(target) + "受到灼烧，持续两次结算。");
        }
    }
};

class Heal final : public Skill {
public:
    Heal() : Skill(SkillKind::Heal) {}

    void apply(Character&, Character& target, BattleLog& log) const override {
        const int restored = target.heal(38);
        log.add("治疗术恢复了 " + std::to_string(restored) + " 点生命。");
    }
};

} // namespace

Skill::Skill(SkillKind kind) : kind(kind) {}

const SkillInfo& Skill::getInfo() const {
    return getSkillInfo(kind);
}

const SkillInfo& getSkillInfo(SkillKind kind) {
    return skillInfo.at(static_cast<std::size_t>(kind));
}

std::unique_ptr<Skill> makeSkill(SkillKind kind) {
    switch (kind) {
        case SkillKind::HeavyStrike:
            return std::make_unique<DamageSkill>(kind, 14, true);
        case SkillKind::IronWall:
            return std::make_unique<IronWall>();
        case SkillKind::Fireball:
            return std::make_unique<Fireball>();
        case SkillKind::ArcaneBlast:
            return std::make_unique<DamageSkill>(kind, 30, false);
        case SkillKind::Heal:
            return std::make_unique<Heal>();
        case SkillKind::Smite:
            return std::make_unique<DamageSkill>(kind, 25, false);
    }
    throw std::invalid_argument("Unknown skill");
}

int physicalDamage(int power, const Character& target) {
    // 防御可以减伤，但物理攻击至少造成一点伤害。
    return std::max(1, power - getValue<CharacterField::Defense>(target));
}

void dealDamage(const Character& user, Character& target, int damage,
                const char* action, BattleLog& log) {
    const int shieldBefore = getValue<CharacterField::Shield>(target);
    const int damageTaken = target.takeDamage(damage);
    const int blocked = shieldBefore - getValue<CharacterField::Shield>(target);

    std::string result = getValue<CharacterField::Name>(user) + "使用" + action
        + "，" + getValue<CharacterField::Name>(target)
        + "损失 " + std::to_string(damageTaken) + " 点生命";
    if (blocked > 0) {
        result += "（护盾吸收 " + std::to_string(blocked) + "）";
    }
    log.add(result + "。");
}
