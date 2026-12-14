#include "../include/Character.hpp"

#include <algorithm>

Character::Character(const std::string& name, const Stats& baseStats)
    : name(name),
      stats{std::max(0, baseStats.maxHp), std::max(0, baseStats.maxMp),
            std::max(0, baseStats.attack), std::max(0, baseStats.defense)},
      hp(stats.maxHp),
      mp(stats.maxMp) {}

const std::string& Character::getName() const {
    return name;
}

int Character::getMaxHp() const {
    return stats.maxHp;
}

int Character::getHp() const {
    return hp;
}

int Character::getMaxMp() const {
    return stats.maxMp;
}

int Character::getMp() const {
    return mp;
}

int Character::getAttack() const {
    return stats.attack;
}

int Character::getDefense() const {
    return stats.defense;
}

int Character::getShield() const {
    return shield;
}

int Character::getBurnRounds() const {
    return burnRounds;
}

int Character::calculatePhysicalDamage(int power) const {
    // 防御可以减伤，但物理攻击至少造成一点伤害。
    return std::max(1, power - stats.defense);
}

int Character::takeDamage(int damage, bool ignoreShield) {
    damage = std::max(0, damage);
    if (!ignoreShield) {
        const int blocked = std::min(damage, shield);
        shield -= blocked;
        damage -= blocked;
    }

    const int damageTaken = std::min(damage, hp);
    hp -= damageTaken;
    return damageTaken;
}

int Character::heal(int amount) {
    if (!isAlive() || amount <= 0) {
        return 0;
    }

    // 先限制治疗量，避免超过生命上限。药水根据实际恢复量决定是否消耗。
    const int missingHp = stats.maxHp - hp;
    if (amount > missingHp) {
        amount = missingHp;
    }
    hp += amount;
    return amount;
}

bool Character::spendMana(int amount) {
    if (amount < 0 || amount > mp) {
        return false;
    }

    mp -= amount;
    return true;
}

bool Character::isAlive() const {
    return hp > 0;
}

void Character::gainShield(int amount) {
    shield = std::max(shield, amount);
}

void Character::clearShield() {
    shield = 0;
}

void Character::applyBurn(int damage) {
    if (damage > 0 && isAlive()) {
        burnRounds = 2;
        burnDamage = damage;
    }
}

int Character::tickBurn() {
    if (burnRounds == 0) {
        return 0;
    }

    const int damageTaken = takeDamage(burnDamage, true);
    --burnRounds;
    if (burnRounds == 0) {
        burnDamage = 0;
    }
    return damageTaken;
}

void Character::recover() {
    hp = stats.maxHp;
    mp = stats.maxMp;
    clearShield();
    burnRounds = 0;
    burnDamage = 0;
}

void dealDamage(const Character& user, Character& target, int damage,
                const std::string& action, BattleLog& log) {
    const int shieldBefore = target.getShield();
    const int damageTaken = target.takeDamage(damage);
    const int blocked = shieldBefore - target.getShield();

    std::string result = user.getName() + "使用" + action
        + "，" + target.getName()
        + "损失 " + std::to_string(damageTaken) + " 点生命";
    if (blocked > 0) {
        result += "（护盾吸收 " + std::to_string(blocked) + "）";
    }
    log.add(result + "。");
}
