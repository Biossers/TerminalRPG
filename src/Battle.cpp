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
        log.add(character.getName()
            + "因灼烧损失 " + std::to_string(damage) + " 点生命。");
    }
}

void takeEnemyAction(EnemyIntent intent, Enemy& enemy, Player& player, BattleLog& log) {
    enemy.clearShield();
    const int power = enemy.getAttack();

    switch (intent) {
        case EnemyIntent::Strike:
            dealDamage(enemy, player, physicalDamage(power, player), "普通攻击", log);
            break;
        case EnemyIntent::Heavy:
            dealDamage(enemy, player, physicalDamage(power + 8, player), "重击", log);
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

} // namespace

std::optional<BattleResult> Battle::run(int stageNumber, const char* stageName,
                                        Player& player, Enemy& enemy,
                                        const ConsoleUI& ui) const {
    BattleLog log;

    for (unsigned int round = 1; player.isAlive() && enemy.isAlive(); ++round) {
        const EnemyIntent intent = enemy.planAction(round);
        ui.showBattleState(stageNumber, stageName, round, player, enemy, intent, log);

        while (true) {
            const auto action = ui.readBattleAction(player);
            if (!action) {
                return std::nullopt;
            }

            switch (*action) {
                case BattleAction::Quit:
                    return BattleResult::Retreated;

                case BattleAction::Inspect:
                    ui.showCharacterDetails(player, enemy);
                    continue;

                case BattleAction::Attack: {
                    player.clearShield();
                    const int damage = physicalDamage(player.getAttack(), enemy);
                    dealDamage(player, enemy, damage, "普通攻击", log);
                    break;
                }

                case BattleAction::FirstSkill:
                case BattleAction::SecondSkill: {
                    const int slot = *action == BattleAction::FirstSkill ? 0 : 1;
                    const Skill& skill = player.getSkill(slot);
                    const SkillInfo& info = skill.getInfo();
                    if (!player.spendMana(info.manaCost)) {
                        ui.showMessage("法力不足，请选择其他行动。");
                        continue;
                    }

                    player.clearShield();
                    Character* target = &enemy;
                    if (info.target == TargetType::Self) {
                        target = &player;
                    }
                    skill.apply(player, *target, log);
                    break;
                }

                case BattleAction::Defend:
                    player.clearShield();
                    player.gainShield(18);
                    log.add("防御生效，获得 18 点护盾。");
                    break;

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
                    break;
                }
            }

            break;
        }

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
