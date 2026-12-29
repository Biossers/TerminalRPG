#include "../include/Game.hpp"

#include "../include/Battle.hpp"
#include "../include/Enemy.hpp"
#include "../include/Profession.hpp"

#include <iterator>
#include <string>

namespace {

using Intent = EnemyIntent;

struct Stage {
    std::string name;
    std::string enemyName;
    Stats stats;
    Enemy::Pattern pattern;
};

const Stage stages[] = {
    {"旧城门", "关卡守卫", {60, 0, 14, 4},
        {Intent::Strike, Intent::Strike, Intent::Heavy, Intent::Guard}},
    {"余烬回廊", "灰烬术士", {76, 0, 14, 3},
        {Intent::Flame, Intent::Guard, Intent::Strike, Intent::Heavy}},
    {"铁脊大厅", "铁脊兽", {96, 0, 17, 6},
        {Intent::Strike, Intent::Heavy, Intent::Guard, Intent::Strike}},
    {"灰烬王座", "灰烬领主", {135, 0, 19, 6},
        {Intent::Strike, Intent::Flame, Intent::Heavy, Intent::Guard}},
    // 保留前四关的位置，让旧存档仍然面对原来的敌人。
    {"王座密道", "伏击者", {112, 0, 20, 4},
        {Intent::Heavy, Intent::Heavy, Intent::Strike, Intent::Guard}},
    {"熔岩栈桥", "熔岩祭司", {124, 0, 19, 4},
        {Intent::Flame, Intent::Guard, Intent::Flame, Intent::Strike}},
    {"黑铁堡垒", "重甲卫士", {126, 0, 20, 8},
        {Intent::Guard, Intent::Heavy, Intent::Strike, Intent::Strike}},
    {"焚风峡谷", "焚风猎手", {130, 0, 20, 5},
        {Intent::Strike, Intent::Flame, Intent::Heavy, Intent::Strike}},
    {"封印之门", "守门巨像", {150, 0, 21, 6},
        {Intent::Heavy, Intent::Guard, Intent::Strike, Intent::Heavy}},
    {"深渊熔炉", "熔心巨龙", {158, 0, 19, 5},
        {Intent::Flame, Intent::Heavy, Intent::Guard, Intent::Strike}}
};

const int stageCount = static_cast<int>(std::size(stages));

} // namespace

Game::Game()
    : saves("data", stageCount) {}

void Game::run() {
    while (true) {
        switch (ui.mainMenu()) {
            case 1:
                if (!runNewGame()) {
                    return;
                }
                break;
            case 2:
                if (!runLoadGame()) {
                    return;
                }
                break;
            case 3:
                ui.showInstructions();
                break;
            case 0:
                return;
            case -1:
                return;
        }
    }
}

bool Game::runNewGame() {
    while (true) {
        const int choice = ui.professionMenu();
        if (choice == -1) {
            return false;
        }
        if (choice == 0) {
            return true;
        }

        const ProfessionChoice profession = static_cast<ProfessionChoice>(choice);
        int confirmed;
        {
            // 离开这个作用域就销毁预览角色及其技能。
            const auto preview = createPlayer(profession, "");
            confirmed = ui.confirmProfession(*preview);
        }
        if (confirmed == -1) {
            return false;
        }
        if (confirmed == 0) {
            continue;
        }

        const std::string name = ui.readCharacterName();
        if (name.empty()) {
            return false;
        }

        const SaveData progress{name, profession, 1};
        const int slot = save(progress);
        if (slot <= 0) {
            return slot == 0;
        }
        return runCampaign(progress);
    }
}

int Game::save(const SaveData& progress) {
    ui.showMessage("========== 选择存档槽位 ==========");
    const auto slots = saves.getSaveSlots();
    ui.showSaveSlots(slots);
    while (true) {
        const int slot = ui.readSaveSlot();
        if (slot <= 0) {
            return slot;
        }

        // 重试沿用已确认的槽号，但槽内的存档可能已经变化。
        bool slotConfirmed = false;
        while (true) {
            const SaveSlot selected = saves.getSaveSlot(slot);
            if (selected.state == SlotState::Unreadable) {
                ui.showMessage("存档损坏或无法读取，请选择其他槽位。");
                break;
            }
            if (!slotConfirmed) {
                const int confirmed = ui.confirmSaveSlot(slot);
                if (confirmed == -1) {
                    return -1;
                }
                if (confirmed == 0) {
                    break;
                }
                slotConfirmed = true;
            }
            if (selected.state == SlotState::Valid) {
                const int choice = ui.confirmOverwrite(slot, selected.data);
                if (choice == -1) {
                    return -1;
                }
                if (choice == 0) {
                    break;
                }
            }

            if (saves.save(slot, progress)) {
                ui.showMessage("已保存到槽位 " + std::to_string(slot) + "，下次从第 " + std::to_string(progress.nextStage) + " 关开始。");
                return slot;
            }
            ui.showMessage("保存失败，请检查存档目录后重试。");
            const int retry = ui.saveRetryMenu();
            if (retry <= 0) {
                return retry;
            }
        }
    }
}

bool Game::runLoadGame() {
    ui.showMessage("========== 存档槽位 ==========");
    const auto slots = saves.getSaveSlots();
    ui.showSaveSlots(slots);

    bool hasSave = false;
    for (const SaveSlot& slot : slots) {
        if (slot.state == SlotState::Valid) {
            hasSave = true;
            break;
        }
    }
    if (!hasSave) {
        ui.showMessage("没有可以读取的存档，请先开始新游戏。");
        return true;
    }

    while (true) {
        const int slot = ui.readSaveSlot();
        if (slot == -1) {
            return false;
        }
        if (slot == 0) {
            return true;
        }
        SaveData progress;
        if (!saves.load(slot, progress)) {
            ui.showMessage("这个槽位的存档无法读取，请重新选择。");
            continue;
        }

        return runCampaign(progress);
    }
}

bool Game::runCampaign(SaveData progress) {
    auto player = createPlayer(progress.profession, progress.name);
    ui.showCharacterSummary(progress.name, progress.profession);

    Battle battle(ui);
    while (progress.nextStage <= stageCount) {
        const Stage& stage = stages[progress.nextStage - 1];
        Enemy enemy(stage.enemyName, stage.stats, stage.pattern);
        const BattleResult result = battle.run(progress.nextStage, stage.name, *player, enemy);
        if (result == BattleResult::InputEnded) {
            return false;
        }

        if (result == BattleResult::Defeat) {
            ui.showMessage("战斗失败，返回主菜单。");
            return true;
        }
        if (result == BattleResult::Retreated) {
            ui.showMessage("已撤退，返回主菜单。");
            return true;
        }

        if (progress.nextStage == stageCount) {
            ui.showMessage("通关！" + player->getName()
                + "击败了" + stage.enemyName + "，完成全部 "
                + std::to_string(stageCount) + " 关。");
            return true;
        }

        ui.showMessage("战斗胜利，已通过" + stage.name + "。");
        // 只推进本局进度，玩家选择保存时才写入文件。
        ++progress.nextStage;
        while (true) {
            const int choice = ui.stageMenu();
            if (choice == -1) {
                return false;
            }

            if (choice == 0) {
                return true;
            }
            
            if (choice == 1) {
                player->rest();
                break;
            }

            // 保存成功或取消都留在关间菜单，只有输入结束才退出游戏。
            if (save(progress) == -1) {
                return false;
            }
        }
    }

    return true;
}
