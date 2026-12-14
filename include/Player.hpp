#pragma once

#include "Character.hpp"
#include "Skill.hpp"

#include <array>
#include <cstddef>
#include <memory>
#include <string>

struct ProfessionPreview;

class Player : public Character {
public:
    const char* getProfessionName() const;
    const Skill& getSkill(std::size_t index) const;
    int getPotionCount() const;
    int usePotion();

    void rest();

protected:
    Player(std::string name, const ProfessionPreview& profession,
           std::unique_ptr<Skill> firstSkill, std::unique_ptr<Skill> secondSkill);

private:
    static constexpr int maxPotions = 2;
    const char* professionName;
    std::array<std::unique_ptr<Skill>, 2> skills;
    int potionCount = maxPotions;
};
