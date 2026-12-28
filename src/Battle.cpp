#include "../include/Battle.hpp"

#include "../include/ConsoleUI.hpp"
#include "../include/Enemy.hpp"
#include "../include/Player.hpp"
#include "../include/Skill.hpp"

#include <sstream>
#include <string>

BattleResult Battle::run(int stageNumber, const std::string& stageName,
                         Player& player, Enemy& enemy,
                         const ConsoleUI& ui) {
    messages.clear();

    for (unsigned int round = 1; player.isAlive() && enemy.isAlive(); ++round) {
        const EnemyIntent intent = enemy.planAction(round);
        ui.showBattleState(stageNumber, stageName, round, player, enemy, intent, messages);

        const TurnResult result = takePlayerAction(player, enemy, ui);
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

        finishTurn(player);
        if (!player.isAlive()) {
            break;
        }

        takeEnemyAction(intent, enemy, player);
        if (player.isAlive()) {
            finishTurn(enemy);
        }
    }

    ui.showBattleSummary(messages);
    return player.isAlive() ? BattleResult::Victory : BattleResult::Defeat;
}

Battle::TurnResult Battle::takePlayerAction(Player& player, Enemy& enemy,
                                            const ConsoleUI& ui) {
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
                addMessage(dealDamage(player, enemy, damage, "普通攻击"));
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
                addMessage(skill.apply(player, enemy));
                return TurnResult::Acted;
            }

            case BattleAction::Defend:
                player.clearShield();
                player.gainShield(18);
                addMessage("防御生效，获得 18 点护盾。");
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
                addMessage("使用一瓶药水，恢复 " + std::to_string(restored) + " 点生命。");
                return TurnResult::Acted;
            }
        }
    }
}

void Battle::finishTurn(Character& character) {
    const int damage = character.tickBurn();
    if (damage > 0) {
        addMessage(character.getName()
            + "因灼烧损失 " + std::to_string(damage) + " 点生命。");
    }
}

void Battle::takeEnemyAction(EnemyIntent intent, Enemy& enemy,
                             Player& player) {
    enemy.clearShield();
    const int power = enemy.getAttack();

    switch (intent) {
        case EnemyIntent::Strike:
            addMessage(dealDamage(enemy, player, player.calculatePhysicalDamage(power), "普通攻击"));
            break;
        case EnemyIntent::Heavy:
            addMessage(dealDamage(enemy, player, player.calculatePhysicalDamage(power + 8), "重击"));
            break;
        case EnemyIntent::Guard:
            enemy.gainShield(12);
            addMessage(enemy.getName() + "防御，获得 12 点护盾。");
            break;
        case EnemyIntent::Flame:
            addMessage(dealDamage(enemy, player, power, "烈焰"));
            if (player.isAlive()) {
                player.applyBurn(4);
                addMessage(player.getName() + "受到灼烧，持续两次结算。");
            }
            break;
    }
}

void Battle::addMessage(const std::string& message) {
    // 火球术会同时返回伤害和灼烧说明，每行算一条记录。
    std::istringstream input(message);
    std::string line;
    while (std::getline(input, line)) {
        messages.push_back(line);
        if (messages.size() > maxEntries) {
            messages.erase(messages.begin());
        }
    }
}
