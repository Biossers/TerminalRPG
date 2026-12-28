#include "../include/ConsoleUI.hpp"

#include "../include/Enemy.hpp"
#include "../include/Profession.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <vector>

int ConsoleUI::mainMenu() const {
    std::cout << "\n================ Terminal RPG ================\n"
              << "1. 开始新游戏\n"
              << "2. 读取存档\n"
              << "3. 操作说明\n"
              << "0. 退出\n";
    return readChoice("请选择操作 [0-3]：", 3);
}

void ConsoleUI::showSaveSlot(int slot, const SaveData& data) const {
    std::cout << slot << ". " << data.name << "（" << getProfessionInfo(data.profession).name
              << "）  下次进入第 " << data.nextStage << " 关\n";
}

void ConsoleUI::showSaveSlots(const std::vector<SaveSlot>& slots) const {
    for (const SaveSlot& slot : slots) {
        if (slot.state == SlotState::Valid) {
            showSaveSlot(slot.number, slot.data);
        } else if (slot.state == SlotState::Empty) {
            std::cout << slot.number << ". 空槽\n";
        } else {
            std::cout << slot.number << ". 存档损坏或无法读取\n";
        }
    }
}

int ConsoleUI::readSaveSlot() const {
    return readChoice("请输入列表里的槽号，0 返回：", saveSlotCount);
}

int ConsoleUI::confirmOverwrite(int slot, const SaveData& data) const {
    showSaveSlot(slot, data);
    return readChoice("确认后将覆盖此存档，原进度无法恢复。1 确认，0 重选槽位：", 1);
}

int ConsoleUI::professionMenu() const {
    std::cout << "\n========== 选择职业 ==========\n";
    for (int choice = 1; choice <= professionCount; ++choice) {
        const ProfessionInfo& profession = getProfessionInfo(static_cast<ProfessionChoice>(choice));
        std::cout << choice << ". " << profession.name
                  << "  生命 " << profession.stats.maxHp
                  << "  法力 " << profession.stats.maxMp
                  << "  " << profession.style << '\n';
    }
    std::cout << "0. 返回主菜单\n";

    return readChoice("请选择职业 [0-3]：", professionCount);
}

int ConsoleUI::confirmProfession(const Player& preview) const {
    std::cout << "\n========== " << preview.getProfessionName() << " ==========\n"
              << "生命 " << preview.getMaxHp() << "  法力 " << preview.getMaxMp()
              << "  攻击 " << preview.getAttack() << "  防御 " << preview.getDefense() << '\n';
    for (std::size_t slot = 0; slot < 2; ++slot) {
        const Skill& skill = preview.getSkill(slot);
        std::cout << skill.getName() << "（" << skill.getManaCost() << " 法力）  "
                  << skill.getDescription() << '\n';
    }
    std::cout << "1. 确认选择\n"
              << "0. 返回职业列表\n";

    return readChoice("请选择操作 [0-1]：", 1);
}

std::string ConsoleUI::readCharacterName() const {
    std::string name;
    while (true) {
        std::cout << "请输入角色名：";
        if (!std::getline(std::cin, name)) {
            return "";
        }

        const auto first = name.find_first_not_of(" \t\r");
        if (first == std::string::npos) {
            std::cout << "角色名不能为空，请重新输入。\n";
            continue;
        }

        const auto last = name.find_last_not_of(" \t\r");
        const auto trimmed = name.substr(first, last - first + 1);
        if (!isValidCharacterName(trimmed)) {
            std::cout << "角色名包含控制字符，请重新输入。\n";
            continue;
        }
        return trimmed;
    }
}

void ConsoleUI::showCharacterSummary(const std::string& name, ProfessionChoice profession) const {
    std::cout << "\n角色名：" << name << "  职业：" << getProfessionInfo(profession).name << '\n';
}

void ConsoleUI::showInstructions() const {
    std::cout << "\n普通攻击、职业技能、防御和药水会消耗一次行动。\n"
              << "注意敌人意图，重击前可以防御。护盾在你下次行动时清除。\n"
              << "灼烧在受影响者行动结束后扣血，持续两次并绕过护盾。\n"
              << "共十关，第四关挑战灰烬领主，第十关挑战熔心巨龙。\n"
              << "进入下一关前会回满生命和法力，并补足两瓶药水。\n"
              << "查看状态不消耗行动。战斗中输入 0 可撤退。\n"
              << "新游戏先创建角色再选存档槽位，已有存档需确认覆盖。前九关获胜后选 2，再选择槽位保存下一关进度。\n";
}

void ConsoleUI::showBattleState(int stageNumber, const std::string& stageName, unsigned int round,
                                const Player& player, const Enemy& enemy, EnemyIntent intent,
                                const BattleLog& log) const {
    std::cout << "\n========== 第 " << stageNumber << " 关  " << stageName
              << "  第 " << round << " 回合 ==========\n"
              << player.getName() << "（" << player.getProfessionName() << "）"
              << "  生命 " << healthBar(player) << ' ' << player.getHp()
              << '/' << player.getMaxHp() << '\n'
              << "法力 " << player.getMp()
              << '/' << player.getMaxMp()
              << "  护盾 " << player.getShield()
              << "  药水 " << player.getPotionCount()
              << "  状态 " << statusText(player) << '\n'
              << enemy.getName()
              << "  生命 " << enemy.getHp()
              << '/' << enemy.getMaxHp()
              << "  护盾 " << enemy.getShield()
              << "  状态 " << statusText(enemy) << '\n'
              << "敌人意图：" << describeIntent(intent) << '\n';
    printBattleEntries(log.entries(), "最近行动");
}

void ConsoleUI::showBattleSummary(const BattleLog& log) const {
    // 结算先显示最新行动，反转副本可以保留日志原来的顺序。
    std::vector<std::string> newestFirst = log.entries();
    std::reverse(newestFirst.begin(), newestFirst.end());
    printBattleEntries(newestFirst, "结算记录（最新行动在前）");
}

void ConsoleUI::showCharacterDetails(const Character& character) const {
    std::cout << character.getName()
              << "  攻击 " << character.getAttack()
              << "  防御 " << character.getDefense()
              << "  状态 " << statusText(character) << '\n';
}

BattleAction ConsoleUI::battleMenu(const Player& player) const {
    const Skill& first = player.getSkill(0);
    const Skill& second = player.getSkill(1);
    std::cout << "\n1. 普通攻击\n"
              << "2. " << first.getName() << "（" << first.getManaCost() << " 法力）\n"
              << "3. " << second.getName() << "（" << second.getManaCost() << " 法力）\n"
              << "4. 防御  5. 喝药水  6. 查看状态\n"
              << "0. 撤退并返回主菜单\n";
    const int choice = readChoice("请选择行动 [0-6]：", 6);
    return static_cast<BattleAction>(choice);
}

int ConsoleUI::stageMenu() const {
    std::cout << "1. 休整并进入下一关\n"
              << "2. 保存游戏（保存成功后返回主菜单）\n"
              << "0. 返回主菜单\n";

    return readChoice("请选择操作 [0-2]：", 2);
}

int ConsoleUI::saveRetryMenu() const {
    return readChoice("1 重试，0 取消保存：", 1);
}

void ConsoleUI::showMessage(const std::string& message) const {
    std::cout << '\n' << message << '\n';
}

int ConsoleUI::readChoice(const std::string& prompt, int maxChoice) const {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return -1;
        }

        std::istringstream input(line);
        int choice;
        if (!(input >> choice)) {
            std::cout << "无效选项，请重新输入。\n";
            continue;
        }

        // 整行只允许一个整数，避免把 2abc 或 1 2 当成有效选项。
        char extra;
        if (input >> extra) {
            std::cout << "无效选项，请重新输入。\n";
            continue;
        }

        if (choice < 0 || choice > maxChoice) {
            std::cout << "无效选项，请重新输入。\n";
            continue;
        }

        return choice;
    }
}

std::string ConsoleUI::healthBar(const Player& player) const {
    constexpr int width = 12;
    const int hp = player.getHp();
    const int maxHp = std::max(1, player.getMaxHp());
    const int filled = hp * width / maxHp;
    return '[' + std::string(filled, '#') + std::string(width - filled, '-') + ']';
}

std::string ConsoleUI::describeIntent(EnemyIntent intent) const {
    switch (intent) {
        case EnemyIntent::Strike: return "普通攻击";
        case EnemyIntent::Heavy: return "重击（高伤害）";
        case EnemyIntent::Guard: return "防御（获得护盾）";
        case EnemyIntent::Flame: return "烈焰（魔法伤害，附带灼烧）";
    }
    return "";
}

std::string ConsoleUI::statusText(const Character& character) const {
    const int rounds = character.getBurnRounds();
    if (rounds == 0) {
        return "正常";
    }

    return "灼烧（剩余 " + std::to_string(rounds) + " 次）";
}

void ConsoleUI::printBattleEntries(const std::vector<std::string>& entries, const std::string& title) const {
    if (entries.empty()) {
        return;
    }

    std::cout << '\n' << title << '\n';
    for (const std::string& entry : entries) {
        std::cout << "  " << entry << '\n';
    }
}
