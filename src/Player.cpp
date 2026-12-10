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
