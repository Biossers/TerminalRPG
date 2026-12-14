#include "../include/ConsoleUI.hpp"

#include "../include/Enemy.hpp"
#include "../include/Profession.hpp"

#include <algorithm>
#include <iostream>
#include <sstream>
#include <vector>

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
    const int rounds = character.getBurnRounds();
    if (rounds == 0) {
        return "正常";
    }

    return "灼烧（剩余 " + std::to_string(rounds) + " 次）";
}

void printBattleEntries(const std::vector<std::string>& entries, const char* title) {
    if (entries.empty()) {
        return;
    }

    std::cout << '\n' << title << '\n';
    for (const std::string& entry : entries) {
        std::cout << "  " << entry << '\n';
    }
}

} // namespace

bool ConsoleUI::readMainMenuChoice(MainMenuChoice& result) const {
    std::cout << "\n================ Terminal RPG ================\n"
              << "1. 新建存档\n"
              << "2. 读取存档\n"
              << "3. 操作说明\n"
              << "0. 退出\n";
    int choice;
    if (!readChoice("请选择操作 [0-3]：", 3, choice)) {
        return false;
    }
    result = static_cast<MainMenuChoice>(choice);
    return true;
}

void ConsoleUI::showSaveSlots(const SaveSlots& slots) const {
    std::cout << "\n========== 存档槽位 ==========\n";
    for (const SaveSlot& entry : slots) {
        std::cout << entry.number << ". ";
        switch (entry.status) {
            case SaveSlotStatus::Empty:
                std::cout << "空槽";
                break;
            case SaveSlotStatus::Ready:
                std::cout << entry.data.name << "（" << getProfessionPreview(entry.data.profession).name
                          << "）  下次进入第 " << entry.data.nextStage << " 关";
                break;
            case SaveSlotStatus::Damaged:
                std::cout << "存档损坏或版本不支持";
                break;
            case SaveSlotStatus::Unreadable:
                std::cout << "无法读取";
                break;
        }
        std::cout << '\n';
    }
}

bool ConsoleUI::readSaveSlotChoice(int& slot) const {
    return readChoice("请输入列表里的槽号，0 返回：", saveSlotCount, slot);
}

bool ConsoleUI::readProfessionChoice(ProfessionChoice& result) const {
    std::cout << "\n========== 选择职业 ==========\n";
    for (int choice = 1; choice <= professionCount; ++choice) {
        const ProfessionPreview& profession = getProfessionPreview(static_cast<ProfessionChoice>(choice));
        std::cout << choice << ". " << profession.name
                  << "  生命 " << profession.stats.maxHp
                  << "  法力 " << profession.stats.maxMp
                  << "  " << profession.style << '\n';
    }
    std::cout << "0. 返回主菜单\n";

    int choice;
    if (!readChoice("请选择职业 [0-3]：", professionCount, choice)) {
        return false;
    }
    result = static_cast<ProfessionChoice>(choice);
    return true;
}

bool ConsoleUI::confirmProfession(const Player& preview, bool& confirmed) const {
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

    int choice;
    if (!readChoice("请选择操作 [0-1]：", 1, choice)) {
        return false;
    }
    confirmed = (choice == 1);
    return true;
}

bool ConsoleUI::readCharacterName(std::string& result) const {
    std::string name;
    while (true) {
        std::cout << "请输入角色名：";
        if (!std::getline(std::cin, name)) {
            return false;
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
        result = trimmed;
        return true;
    }
}

void ConsoleUI::showCharacterSummary(const std::string& name, ProfessionChoice profession) const {
    std::cout << "\n角色名：" << name << "  职业：" << getProfessionPreview(profession).name << '\n';
}

void ConsoleUI::showInstructions() const {
    std::cout << "\n普通攻击、职业技能、防御和药水会消耗一次行动。\n"
              << "注意敌人意图，重击前可以防御。护盾在你下次行动时清除。\n"
              << "灼烧在受影响者行动结束后扣血，持续两次并绕过护盾。\n"
              << "进入下一关前会回满生命和法力，并补足两瓶药水。\n"
              << "查看状态不消耗行动。战斗中输入 0 可撤退。\n"
              << "先成功新建或读取一个存档，再进入战斗。打赢普通关后可手动保存到下一关。\n";
}

void ConsoleUI::showBattleState(int stageNumber, const char* stageName, unsigned int round,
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

void ConsoleUI::showCharacterDetails(const Player& player, const Enemy& enemy) const {
    std::cout << "\n角色状态\n";
    const Character* characters[] = {&player, &enemy};
    for (const Character* character : characters) {
        std::cout << character->getName()
                  << "  攻击 " << character->getAttack()
                  << "  防御 " << character->getDefense()
                  << "  状态 " << statusText(*character) << '\n';
    }
}

bool ConsoleUI::readBattleAction(const Player& player, BattleAction& result) const {
    const Skill& first = player.getSkill(0);
    const Skill& second = player.getSkill(1);
    std::cout << "\n1. 普通攻击\n"
              << "2. " << first.getName() << "（" << first.getManaCost() << " 法力）\n"
              << "3. " << second.getName() << "（" << second.getManaCost() << " 法力）\n"
              << "4. 防御  5. 喝药水  6. 查看状态\n"
              << "0. 撤退并返回主菜单\n";
    int choice;
    if (!readChoice("请选择行动 [0-6]：", 6, choice)) {
        return false;
    }
    result = static_cast<BattleAction>(choice);
    return true;
}

bool ConsoleUI::readStageChoice(StageChoice& result) const {
    std::cout << "1. 休整并进入下一关\n"
              << "2. 更新当前存档并返回主菜单\n"
              << "3. 另存到新槽并返回主菜单\n"
              << "0. 返回主菜单\n";

    int choice;
    if (!readChoice("请选择操作 [0-3]：", 3, choice)) {
        return false;
    }
    result = static_cast<StageChoice>(choice);
    return true;
}

bool ConsoleUI::readSaveRetry(bool& retry) const {
    int choice;
    if (!readChoice("1 重试，0 返回主菜单：", 1, choice)) {
        return false;
    }
    retry = (choice == 1);
    return true;
}

void ConsoleUI::showMessage(const std::string& message) const {
    std::cout << '\n' << message << '\n';
}

bool ConsoleUI::readChoice(const char* prompt, int maxChoice, int& result) const {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return false;
        }

        // 检查整行，避免把 2abc 或 1 2 当成有效选项。
        std::istringstream input(line);
        int choice;
        char extra;
        if (input >> choice && !(input >> extra) && choice >= 0 && choice <= maxChoice) {
            result = choice;
            return true;
        }

        std::cout << "无效选项，请重新输入。\n";
    }
}

std::string ConsoleUI::healthBar(const Player& player) const {
    constexpr int width = 12;
    const int hp = player.getHp();
    const int maxHp = std::max(1, player.getMaxHp());
    const int filled = hp * width / maxHp;
    return '[' + std::string(filled, '#') + std::string(width - filled, '-') + ']';
}
