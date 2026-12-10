#include "../include/Player.hpp"

#include "../include/Profession.hpp"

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

const std::string& Character::getStatus() const {
    return status;
}

int Character::getStatusRemainingRounds() const {
    return statusRemainRounds;
}

int Character::takeDamage(int damage, bool ignoreShield) {
    damage = std::max(0, damage);
    if (!ignoreShield) {
        const int blocked = std::min(damage, shield);
        shield -= blocked;
        damage -= blocked;
    }

    // 返回实际扣除的生命，让结算显示与角色状态一致。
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
        status = "灼烧";
        statusRemainRounds = 2;
        burnDamage = damage;
    }
}

int Character::tickBurn() {
    if (statusRemainRounds == 0) {
        return 0;
    }

    const int damageTaken = takeDamage(burnDamage, true);
    if (--statusRemainRounds == 0) {
        status.clear();
        burnDamage = 0;
    }
    return damageTaken;
}

void Character::recover() {
    hp = maxHp;
    mp = maxMp;
    clearShield();
    status.clear();
    statusRemainRounds = 0;
    burnDamage = 0;
}

Player::Player(std::string name, const ProfessionPreview& profession)
    : Character(std::move(name), profession.stats),
      professionName(profession.name),
      skills{makeSkill(profession.firstSkill), makeSkill(profession.secondSkill)} {}

const char* Player::getProfessionName() const {
    return professionName;
}

const Skill& Player::getSkill(std::size_t index) const {
    return *skills.at(index);
}

int Player::getPotionCount() const {
    return potionCount;
}

int Player::usePotion() {
    if (potionCount == 0) {
        return 0;
    }

    const int restored = heal(35);
    if (restored > 0) {
        --potionCount;
    }
    return restored;
}

void Player::rest() {
    recover();
    potionCount = maxPotions;
}
