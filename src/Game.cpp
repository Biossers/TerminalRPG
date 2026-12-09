#include "../include/Game.hpp"

#include "../include/Battle.hpp"
#include "../include/Enemy.hpp"
#include "../include/Profession.hpp"

#include <algorithm>
#include <array>
#include <memory>
#include <stdexcept>

namespace {

using Intent = EnemyIntent;

struct Stage {
    const char* name;
    const char* enemyName;
    Stats stats;
    Enemy::Pattern pattern;
};

constexpr std::array<Stage, 4> stages{{
    {"¾É³ÇÃÅ", "¹Ø¿¨ÊØÎÀ", {60, 0, 14, 4},
        {Intent::Strike, Intent::Strike, Intent::Heavy, Intent::Guard}},
    {"Óà½ý»ØÀÈ", "»Ò½ýÊõÊ¿", {76, 0, 14, 3},
        {Intent::Flame, Intent::Guard, Intent::Strike, Intent::Heavy}},
    {"Ìú¼¹´óÌü", "Ìú¼¹ÊÞ", {96, 0, 17, 6},
        {Intent::Strike, Intent::Heavy, Intent::Guard, Intent::Strike}},
    {"»Ò½ýÍõ×ù", "»Ò½ýÁìÖ÷", {135, 0, 19, 6},
        {Intent::Strike, Intent::Flame, Intent::Heavy, Intent::Guard}}
}};

std::unique_ptr<Player> createPlayer(ProfessionChoice profession, const std::string& name) {
    switch (profession) {
        case ProfessionChoice::Warrior:
            return std::make_unique<Warrior>(name);
        case ProfessionChoice::Mage:
            return std::make_unique<Mage>(name);
        case ProfessionChoice::Priest:
            return std::make_unique<Priest>(name);
        case ProfessionChoice::Back:
            break;
    }
    throw std::invalid_argument("Unknown profession");
}

} // namespace

Game::Game(const std::filesystem::path& saveDirectory)
    : saves(saveDirectory, static_cast<int>(stages.size())) {}

void Game::run() {
    while (const auto choice = ui.readMainMenuChoice()) {
        switch (*choice) {
            case MainMenuChoice::Exit:
                return;
            case MainMenuChoice::NewSave:
                if (!runNewGame()) {
                    return;
                }
                break;
            case MainMenuChoice::Instructions:
                ui.showInstructions();
                break;
            case MainMenuChoice::Load:
                if (!runLoadGame()) {
                    return;
                }
                break;
        }
    }
}
