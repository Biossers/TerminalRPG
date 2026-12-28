#include "../include/Game.hpp"

#include "../include/Battle.hpp"
#include "../include/Enemy.hpp"
#include "../include/Profession.hpp"

#include <iterator>

namespace {

using Intent = EnemyIntent;

struct Stage {
    const char* name;
    const char* enemyName;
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
        {Intent::Strike, Intent::Flame, Intent::Heavy, Intent::Guard}}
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

int Game::chooseNewGameSlot(bool& overwrite) const {
    ui.showMessage("========== 选择新游戏存档槽位 ==========");
    showSaveSlots();
    while (true) {
        const int slot = ui.readSaveSlot();
        if (slot <= 0) {
            return slot;
        }
        if (saves.isEmpty(slot)) {
            overwrite = false;
            return slot;
        }

        SaveData current;
        if (!saves.load(slot, current)) {
            ui.showMessage("存档损坏或无法读取，请选择其他槽位。");
            continue;
        }
        const int choice = ui.confirmOverwrite(slot, current);
        if (choice == -1) {
            return -1;
        }
        if (choice == 1) {
            overwrite = true;
            return slot;
        }
    }
}

bool Game::runNewGame() {
    bool overwrite = false;
    const int slot = chooseNewGameSlot(overwrite);
    if (slot <= 0) {
        return slot == 0;
    }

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

        const SaveData save{name, profession, 1};
        return startNewCampaign(slot, overwrite, save);
    }
}

bool Game::startNewCampaign(int slot, bool overwrite, const SaveData& save) {
    while (true) {
        const bool saved = overwrite ? saves.update(slot, save) : saves.createAt(slot, save);
        if (saved) {
            ui.showMessage("已新建存档 " + std::to_string(slot) + "。");
            return runCampaign(slot, save);
        }
        ui.showMessage("建档失败，请检查存档目录后重试。");
        const int retry = ui.saveRetryMenu();
        if (retry == -1) {
            return false;
        }
        if (retry == 0) {
            return true;
        }
    }
}

bool Game::showSaveSlots() const {
    bool hasSave = false;
    for (int slot = 1; slot <= saveSlotCount; ++slot) {
        SaveData data;
        if (saves.load(slot, data)) {
            ui.showSaveSlot(slot, data);
            hasSave = true;
        } else {
            ui.showSaveSlot(slot, saves.isEmpty(slot) ? "空槽" : "存档损坏或无法读取");
        }
    }
    return hasSave;
}

bool Game::runLoadGame() {
    ui.showMessage("========== 存档槽位 ==========");
    if (!showSaveSlots()) {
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
        SaveData save;
        if (!saves.load(slot, save)) {
            ui.showMessage("这个槽位的存档无法读取，请重新选择。");
            continue;
        }

        return runCampaign(slot, save);
    }
}

bool Game::runCampaign(int slot, const SaveData& save) {
    auto player = createPlayer(save.profession, save.name);
    ui.showCharacterSummary(save.name, save.profession);

    const Battle battle;
    for (int stageNumber = save.nextStage; stageNumber <= stageCount; ++stageNumber) {
        const Stage& stage = stages[stageNumber - 1];
        Enemy enemy(stage.enemyName, stage.stats, stage.pattern);
        const BattleResult result = battle.run(stageNumber, stage.name, *player, enemy, ui);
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

        if (stageNumber == stageCount) {
            ui.showMessage(std::string("通关！") + player->getName()
                + "击败了灰烬领主，完成全部四关。");
            return true;
        }

        ui.showMessage(std::string("战斗胜利，已通过") + stage.name + "。");
        const SaveData nextSave{save.name, save.profession, stageNumber + 1};
        const StageResult next = handleStageVictory(slot, nextSave);
        if (next == StageResult::InputEnded) {
            return false;
        }
        if (next == StageResult::BackToMenu) {
            return true;
        }

        player->rest();
    }

    return true;
}

Game::StageResult Game::handleStageVictory(int slot, const SaveData& nextSave) const {
    while (true) {
        const int choice = ui.stageMenu();
        if (choice == -1) {
            return StageResult::InputEnded;
        }
        if (choice == 0) {
            return StageResult::BackToMenu;
        }
        if (choice == 1) {
            return StageResult::Continue;
        }

        // 选项 2 更新当前档，选项 3 另存到空槽。
        int targetSlot = slot;
        bool saved;
        if (choice == 3) {
            targetSlot = saves.create(nextSave);
            if (targetSlot == 0) {
                ui.showMessage("存档槽已满，可以更新当前存档或继续游戏。");
                continue;
            }
            saved = targetSlot > 0;
        } else {
            saved = saves.update(slot, nextSave);
        }

        if (saved) {
            ui.showMessage("已保存到槽位 " + std::to_string(targetSlot) + "，下次从第 "
                + std::to_string(nextSave.nextStage) + " 关开始。");
            return StageResult::BackToMenu;
        }
        ui.showMessage("保存失败，请检查存档目录后重试。");
    }
}
