#include "../include/Player.hpp"

#include "../include/Profession.hpp"

#include <utility>

Player::Player(std::string name, const ProfessionPreview& profession,
               std::unique_ptr<Skill> firstSkill, std::unique_ptr<Skill> secondSkill)
    : Character(std::move(name), profession.stats),
      professionName(profession.name),
      skills{std::move(firstSkill), std::move(secondSkill)} {}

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
