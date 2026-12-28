#include "../include/Profession.hpp"

#include <cassert>
#include <climits>
#include <iostream>
#include <stdexcept>
#include <string>

void testBaseStats() {
    std::string name = "小明";
    Stats stats{100, 50, 15, 5};
    Character hero(name, stats);

    // 构造时保存了副本，修改原变量不影响角色。
    name = "小红";
    stats.maxHp = 200;
    assert(hero.getName() == "小明");
    assert(hero.getMaxHp() == 100 && hero.getHp() == 100);
    assert(hero.getMaxMp() == 50 && hero.getMp() == 50);
    assert(hero.getAttack() == 15 && hero.getDefense() == 5);
    assert(hero.calculatePhysicalDamage(3) == 1);

    Character invalid("异常属性", {-1, -2, -3, -4});
    assert(invalid.getHp() == 0 && invalid.getMp() == 0);
    assert(invalid.getAttack() == 0 && invalid.getDefense() == 0);
}

void testDamageAndHealing() {
    Character hero("测试角色", {100, 50, 15, 5});
    hero.gainShield(20);
    hero.gainShield(10);
    hero.takeDamage(30);
    assert(hero.getShield() == 0 && hero.getHp() == 90);

    hero.heal(-5);
    assert(hero.getHp() == 90);
    // 即使传入最大的整数，也只能补足缺少的 10 点生命。
    const int restored = hero.heal(INT_MAX);
    assert(restored == 10 && hero.getHp() == 100);

    hero.takeDamage(150);
    hero.heal(20);
    assert(!hero.isAlive() && hero.getHp() == 0);
}

void testBurnAndRest() {
    Warrior player("战士");
    player.usePotion();
    assert(player.getPotionCount() == 2);

    player.gainShield(28);
    player.applyBurn(4);
    player.tickBurn();
    assert(player.getHp() == 116 && player.getShield() == 28);

    // 再次灼烧刷新为两次，使用新的伤害值。
    player.applyBurn(6);
    player.tickBurn();
    player.tickBurn();
    assert(player.getHp() == 104 && player.getBurnRounds() == 0);

    player.usePotion();
    assert(player.getHp() == 120 && player.getPotionCount() == 1);
    player.spendMana(8);
    player.applyBurn(4);
    player.tickBurn();
    player.rest();
    assert(player.getHp() == 120 && player.getMp() == 30);
    assert(player.getShield() == 0 && player.getBurnRounds() == 0);
    assert(player.getPotionCount() == 2);
}

void testSkills(const Player& player, const std::string& first, const std::string& second) {
    assert(player.getSkill(0).getName() == first);
    assert(player.getSkill(1).getName() == second);

    // 下标只有 0 和 1，越界时应抛出异常。
    bool rejected = false;
    try {
        player.getSkill(2);
    } catch (const std::out_of_range&) {
        rejected = true;
    }
    assert(rejected);
}

void testSkillResults() {
    Mage mage("法师");
    Character target("守卫", {30, 0, 10, 2});
    target.gainShield(5);
    const Skill& fireball = mage.getSkill(0);
    const std::string hit = fireball.apply(mage, target);
    assert(target.getHp() == 13 && target.getBurnRounds() == 2);
    assert(hit.find("护盾吸收 5") != std::string::npos);
    assert(hit.find("\n守卫受到灼烧") != std::string::npos);
    const std::string kill = fireball.apply(mage, target);
    assert(!target.isAlive() && kill.find("灼烧") == std::string::npos);
    assert(mage.getMp() == mage.getMaxMp());  // 法力由战斗扣除。

    Priest priest("牧师");
    priest.takeDamage(5);
    assert(priest.getSkill(0).apply(priest, target) == "治疗术恢复了 5 点生命。");
    assert(priest.getHp() == priest.getMaxHp());
}

int main() {
    testBaseStats();
    testDamageAndHealing();
    testBurnAndRest();
    testSkillResults();

    Warrior warrior("甲");
    Mage mage("乙");
    Priest priest("丙");
    testSkills(warrior, "重击", "铁壁");
    testSkills(mage, "火球术", "奥术冲击");
    testSkills(priest, "治疗术", "惩戒");

    std::cout << "角色与技能测试全部通过。\n";
    return 0;
}
