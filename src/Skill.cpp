#include "../include/Skill.hpp"

#include "../include/Character.hpp"

#include <string>

Skill::Skill(const std::string& name, const std::string& description, int manaCost)
    : name(name), description(description), manaCost(manaCost) {}

const std::string& Skill::getName() const {
    return name;
}

const std::string& Skill::getDescription() const {
    return description;
}

int Skill::getManaCost() const {
    return manaCost;
}

HeavyStrike::HeavyStrike() : Skill("重击", "造成较高的物理伤害。", 8) {}

void HeavyStrike::apply(Character& user, Character& enemy, BattleLog& log) const {
    const int damage = enemy.calculatePhysicalDamage(user.getAttack() + 14);
    dealDamage(user, enemy, damage, getName(), log);
}

IronWall::IronWall() : Skill("铁壁", "获得 28 点临时护盾。", 6) {}

void IronWall::apply(Character& user, Character&, BattleLog& log) const {
    user.gainShield(28);
    log.add("铁壁生效，获得 28 点护盾。");
}

Fireball::Fireball() : Skill("火球术", "造成魔法伤害，并施加两次灼烧。", 10) {}

void Fireball::apply(Character& user, Character& enemy, BattleLog& log) const {
    dealDamage(user, enemy, 22, getName(), log);
    if (enemy.isAlive()) {
        enemy.applyBurn(6);
        log.add(enemy.getName() + "受到灼烧，持续两次结算。");
    }
}

ArcaneBlast::ArcaneBlast() : Skill("奥术冲击", "造成 30 点魔法伤害。", 8) {}

void ArcaneBlast::apply(Character& user, Character& enemy, BattleLog& log) const {
    dealDamage(user, enemy, 30, getName(), log);
}

Heal::Heal() : Skill("治疗术", "恢复最多 38 点生命。", 10) {}

void Heal::apply(Character& user, Character&, BattleLog& log) const {
    const int restored = user.heal(38);
    log.add("治疗术恢复了 " + std::to_string(restored) + " 点生命。");
}

Smite::Smite() : Skill("惩戒", "造成 25 点魔法伤害。", 8) {}

void Smite::apply(Character& user, Character& enemy, BattleLog& log) const {
    dealDamage(user, enemy, 25, getName(), log);
}
