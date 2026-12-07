#include "../include/ConsoleUI.hpp"

#include "../include/Enemy.hpp"
#include "../include/Profession.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

const char* describeIntent(EnemyIntent intent) {
    switch (intent) {
        case EnemyIntent::Strike: return "普通攻击";
        case EnemyIntent::Heavy: return "重击（高伤害）";
        case EnemyIntent::Guard: return "防御（获得护盾）";
        case EnemyIntent::Flame: return "烈焰（魔法伤害，附带灼烧）";
    }
    return "";
}

std::string statusText(const Character& character) {
    const int rounds = getValue<CharacterField::StatusRemainRounds>(character);
    if (rounds == 0) {
        return "正常";
    }

    return getValue<CharacterField::Status>(character)
        + "（剩余 " + std::to_string(rounds) + " 次）";
}

void showSkill(const SkillInfo& skill) {
    std::cout << skill.name << "（" << skill.manaCost << " 法力）  "
              << skill.description << '\n';
}

void showStats(const Character& character) {
    std::cout << getValue<CharacterField::Name>(character)
              << "  攻击 " << getValue<CharacterField::Attack>(character)
              << "  防御 " << getValue<CharacterField::Defense>(character)
              << "  状态 " << statusText(character) << '\n';
}

} // namespace

ConsoleUI::ConsoleUI() {
#ifdef _WIN32
    const auto output = GetStdHandle(STD_OUTPUT_HANDLE);
    // 输出被重定向或终端不支持颜色时，照常打印普通文本。
    if (GetConsoleMode(output, &previousOutputMode)) {
        colorEnabled = SetConsoleMode(output,
            previousOutputMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING) != 0;
    }
#endif
}

ConsoleUI::~ConsoleUI() {
#ifdef _WIN32
    if (colorEnabled) {
        SetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), previousOutputMode);
    }
#endif
}

std::optional<MainMenuChoice> ConsoleUI::readMainMenuChoice() const {
    std::cout << "\n================ Terminal RPG ================\n"
              << "1. 新建存档\n"
              << "2. 读取存档\n"
              << "3. 操作说明\n"
              << "0. 退出\n";
    const auto choice = readChoice("请选择操作 [0-3]：", 3);
    if (!choice) {
        return std::nullopt;
    }
    return static_cast<MainMenuChoice>(*choice);
}
