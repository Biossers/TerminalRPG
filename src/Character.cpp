#include "../include/Character.hpp"

#include <algorithm>
#include <utility>

Character::Character(std::string name, const Stats& stats)
    : name(std::move(name)),
      maxHp(std::max(0, stats.maxHp)),
      hp(maxHp),
      maxMp(std::max(0, stats.maxMp)),
      mp(maxMp),
      attack(std::max(0, stats.attack)),
      defense(std::max(0, stats.defense)) {}

const std::string& Character::getName() const {
    return name;
}

int Character::getMaxHp() const {
    return maxHp;
}

int Character::getHp() const {
    return hp;
}

int Character::getMaxMp() const {
    return maxMp;
}

int Character::getMp() const {
    return mp;
}

int Character::getAttack() const {
    return attack;
}

int Character::getDefense() const {
    return defense;
}

int Character::getShield() const {
    return shield;
}

int Character::getBurnRounds() const {
    return burnRounds;
}

int Character::calculatePhysicalDamage(int power) const {
    // 防御可以减伤，但物理攻击至少造成一点伤害。
    return std::max(1, power - defense);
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
    if (!isAlive()) {
        return 0;
    }

    const int restored = std::clamp(amount, 0, maxHp - hp);
    hp += restored;
    return restored;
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
    hp = maxHp;
    mp = maxMp;
    clearShield();
    burnRounds = 0;
    burnDamage = 0;
}

void dealDamage(const Character& user, Character& target, int damage,
                const char* action, BattleLog& log) {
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
