#include "../include/Battle.hpp"

#include "../include/ConsoleUI.hpp"
#include "../include/Enemy.hpp"
#include "../include/Player.hpp"
#include "../include/Skill.hpp"

#include <string>

namespace {

void finishTurn(Character& character, BattleLog& log) {
    const int damage = character.tickBurn();
    if (damage > 0) {
        log.add(getValue<CharacterField::Name>(character)
            + "因灼烧损失 " + std::to_string(damage) + " 点生命。");
    }
}

bool useSkill(const Skill& skill, Player& player, Enemy& enemy,
              const ConsoleUI& ui, BattleLog& log) {
    const auto& info = skill.getInfo();
    if (!player.spendMana(info.manaCost)) {
        ui.showMessage("法力不足，请选择其他行动。");
        return false;
    }

    player.clearShield();
    Character& target = info.target == TargetType::Self
        ? static_cast<Character&>(player) : static_cast<Character&>(enemy);
    skill.apply(player, target, log);
    return true;
}

bool usePotion(Player& player, const ConsoleUI& ui, BattleLog& log) {
    const int restored = player.usePotion();
    if (restored == 0) {
        ui.showMessage(player.getPotionCount() == 0
            ? "药水已经用完，请选择其他行动。" : "生命已满，药水未使用。");
        return false;
    }

    player.clearShield();
    log.add("使用一瓶药水，恢复 " + std::to_string(restored) + " 点生命。");
    return true;
}

bool takePlayerAction(BattleAction action, Player& player, Enemy& enemy,
                      const ConsoleUI& ui, BattleLog& log) {
    switch (action) {
        case BattleAction::Attack:
            player.clearShield();
            dealDamage(player, enemy,
                       physicalDamage(getValue<CharacterField::Attack>(player), enemy),
                       "普通攻击", log);
            return true;
        case BattleAction::FirstSkill:
            return useSkill(player.getSkill(0), player, enemy, ui, log);
        case BattleAction::SecondSkill:
            return useSkill(player.getSkill(1), player, enemy, ui, log);
        case BattleAction::Defend:
            player.clearShield();
            player.gainShield(18);
            log.add("防御生效，获得 18 点护盾。");
            return true;
        case BattleAction::Potion:
            return usePotion(player, ui, log);
        case BattleAction::Inspect:
            ui.showCharacterDetails(player, enemy);
            return false;
        case BattleAction::Quit:
            return false;
    }
    return false;
}

void takeEnemyAction(EnemyIntent intent, Enemy& enemy, Player& player, BattleLog& log) {
    enemy.clearShield();
    const int power = getValue<CharacterField::Attack>(enemy);

    switch (intent) {
        case EnemyIntent::Strike:
            dealDamage(enemy, player, physicalDamage(power, player), "普通攻击", log);
            break;
        case EnemyIntent::Heavy:
            dealDamage(enemy, player, physicalDamage(power + 8, player), "重击", log);
            break;
        case EnemyIntent::Guard:
            enemy.gainShield(12);
            log.add(getValue<CharacterField::Name>(enemy) + "防御，获得 12 点护盾。");
            break;
        case EnemyIntent::Flame:
            dealDamage(enemy, player, power, "烈焰", log);
            if (player.isAlive()) {
                player.applyBurn(4);
                log.add(getValue<CharacterField::Name>(player) + "受到灼烧，持续两次结算。");
            }
            break;
    }
}

} // namespace

std::optional<BattleResult> Battle::run(int stageNumber, const char* stageName, Player& player,
                                        Enemy& enemy, const ConsoleUI& ui) const {
    BattleLog log;
    unsigned int round = 1;
    while (player.isAlive() && enemy.isAlive()) {
        // 本轮只计算一次敌人意图。无效输入和查看状态都不推进回合。
        const auto intent = enemy.planAction(round);
        ui.showBattleState(stageNumber, stageName, round, player, enemy, intent, log);
        while (true) {
            const auto action = ui.readBattleAction(player);
            if (!action) {
                return std::nullopt;
            }
            if (*action == BattleAction::Quit) {
                return BattleResult::Retreated;
            }
            if (takePlayerAction(*action, player, enemy, ui, log)) {
                break;
            }
        }

        if (!enemy.isAlive()) {
            break;
        }

        finishTurn(player, log);
        if (!player.isAlive()) {
            break;
        }

        takeEnemyAction(intent, enemy, player, log);
        if (!player.isAlive()) {
            break;
        }

        finishTurn(enemy, log);
        ++round;
    }

    ui.showBattleLog(log);
    return player.isAlive() ? BattleResult::Victory : BattleResult::Defeat;
}
