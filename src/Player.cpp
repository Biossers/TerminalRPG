#include "../include/Player.hpp"

#include "../include/Profession.hpp"

Player::Player(const std::string& name, const ProfessionInfo& profession)
    : Character(name, profession.stats),
      professionName(profession.name) {}

const std::string& Player::getProfessionName() const {
    return professionName;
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
