#include "../include/Battle.hpp"

#include "../include/ConsoleUI.hpp"
#include "../include/Enemy.hpp"
#include "../include/Player.hpp"
#include "../include/Skill.hpp"

#include <string>

BattleResult Battle::run(int stageNumber, const std::string& stageName,
                         Player& player, Enemy& enemy,
                         const ConsoleUI& ui) const {
    BattleLog log;

    for (unsigned int round = 1; player.isAlive() && enemy.isAlive(); ++round) {
        const EnemyIntent intent = enemy.planAction(round);
        ui.showBattleState(stageNumber, stageName, round, player, enemy, intent, log);

        const TurnResult result = takePlayerAction(player, enemy, ui, log);
        if (result == TurnResult::Retreated) {
            return BattleResult::Retreated;
        }
        if (result == TurnResult::InputEnded) {
            return BattleResult::InputEnded;
        }

        // 击倒对方后立即结束战斗，不再结算后续行动。
        if (!enemy.isAlive()) {
            break;
        }

        finishTurn(player, log);
        if (!player.isAlive()) {
            break;
        }

        takeEnemyAction(intent, enemy, player, log);
        if (player.isAlive()) {
            finishTurn(enemy, log);
        }
    }

    ui.showBattleSummary(log);
    return player.isAlive() ? BattleResult::Victory : BattleResult::Defeat;
}

Battle::TurnResult Battle::takePlayerAction(Player& player, Enemy& enemy,
                                            const ConsoleUI& ui, BattleLog& log) const {
    // 查看状态或行动失败时允许重选，保留旧护盾和本轮敌人的意图。
    while (true) {
        const BattleAction action = ui.battleMenu(player);
        switch (action) {
            case BattleAction::InputEnded:
                return TurnResult::InputEnded;

            case BattleAction::Quit:
                return TurnResult::Retreated;

            case BattleAction::Inspect:
                ui.showMessage("角色状态");
                ui.showCharacterDetails(player);
                ui.showCharacterDetails(enemy);
                continue;

            case BattleAction::Attack: {
                player.clearShield();
                const int damage = enemy.calculatePhysicalDamage(player.getAttack());
                dealDamage(player, enemy, damage, "普通攻击", log);
                return TurnResult::Acted;
            }

            case BattleAction::FirstSkill:
            case BattleAction::SecondSkill: {
                const int slot = action == BattleAction::FirstSkill ? 0 : 1;
                const Skill& skill = player.getSkill(slot);
                if (!player.spendMana(skill.getManaCost())) {
                    ui.showMessage("法力不足，请选择其他行动。");
                    continue;
                }

                player.clearShield();
                skill.apply(player, enemy, log);
                return TurnResult::Acted;
            }

            case BattleAction::Defend:
                player.clearShield();
                player.gainShield(18);
                log.add("防御生效，获得 18 点护盾。");
                return TurnResult::Acted;

            case BattleAction::Potion: {
                const int restored = player.usePotion();
                if (restored == 0) {
                    ui.showMessage(player.getPotionCount() == 0
                        ? "药水已经用完，请选择其他行动。"
                        : "生命已满，药水未使用。");
                    continue;
                }

                player.clearShield();
                log.add("使用一瓶药水，恢复 " + std::to_string(restored) + " 点生命。");
                return TurnResult::Acted;
            }
        }
    }
}

void Battle::finishTurn(Character& character, BattleLog& log) const {
    const int damage = character.tickBurn();
    if (damage > 0) {
        log.add(character.getName()
            + "因灼烧损失 " + std::to_string(damage) + " 点生命。");
    }
}

void Battle::takeEnemyAction(EnemyIntent intent, Enemy& enemy,
                             Player& player, BattleLog& log) const {
    enemy.clearShield();
    const int power = enemy.getAttack();

    switch (intent) {
        case EnemyIntent::Strike:
            dealDamage(enemy, player, player.calculatePhysicalDamage(power), "普通攻击", log);
            break;
        case EnemyIntent::Heavy:
            dealDamage(enemy, player, player.calculatePhysicalDamage(power + 8), "重击", log);
            break;
        case EnemyIntent::Guard:
            enemy.gainShield(12);
            log.add(enemy.getName() + "防御，获得 12 点护盾。");
            break;
        case EnemyIntent::Flame:
            dealDamage(enemy, player, power, "烈焰", log);
            if (player.isAlive()) {
                player.applyBurn(4);
                log.add(player.getName() + "受到灼烧，持续两次结算。");
            }
            break;
    }
}
