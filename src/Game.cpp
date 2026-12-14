#include "../include/Game.hpp"

#include "../include/Battle.hpp"
#include "../include/Enemy.hpp"
#include "../include/Profession.hpp"

#include <array>

namespace {

using Intent = EnemyIntent;

struct Stage {
    const char* name;
    const char* enemyName;
    Stats stats;
    Enemy::Pattern pattern;
};

constexpr std::array<Stage, 4> stages{{
    {"旧城门", "关卡守卫", {60, 0, 14, 4},
        {Intent::Strike, Intent::Strike, Intent::Heavy, Intent::Guard}},
    {"余烬回廊", "灰烬术士", {76, 0, 14, 3},
        {Intent::Flame, Intent::Guard, Intent::Strike, Intent::Heavy}},
    {"铁脊大厅", "铁脊兽", {96, 0, 17, 6},
        {Intent::Strike, Intent::Heavy, Intent::Guard, Intent::Strike}},
    {"灰烬王座", "灰烬领主", {135, 0, 19, 6},
        {Intent::Strike, Intent::Flame, Intent::Heavy, Intent::Guard}}
}};

} // namespace

Game::Game(const std::string& saveDirectory)
    : saves(saveDirectory, static_cast<int>(stages.size())) {}

void Game::run() {
    MainMenuChoice choice;
    while (ui.readMainMenuChoice(choice)) {
        switch (choice) {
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

bool Game::runNewGame() {
    ProfessionChoice profession;
    while (ui.readProfessionChoice(profession)) {
        if (profession == ProfessionChoice::Back) {
            return true;
        }

        bool confirmed;
        // 用真实职业预览技能，避免在菜单中重复配置。
        const auto preview = createPlayer(profession, "");
        if (!ui.confirmProfession(*preview, confirmed)) {
            return false;
        }
        if (!confirmed) {
            continue;
        }

        std::string name;
        if (!ui.readCharacterName(name)) {
            return false;
        }

        const SaveData save{name, profession, 1};
        return startNewCampaign(save);
    }
    return false;
}

bool Game::startNewCampaign(const SaveData& save) {
    while (true) {
        int slot;
        const CreateResult result = saves.createSlot(save, slot);
        if (result == CreateResult::Saved) {
            ui.showMessage("已新建存档 " + std::to_string(slot) + "。");
            return runCampaign(slot, save);
        }
        if (result == CreateResult::Full) {
            ui.showMessage("存档槽已满，请读取已有存档。");
            return true;
        }

        ui.showMessage("建档失败，请检查存档目录后重试。");
        bool retry;
        if (!ui.readSaveRetry(retry)) {
            return false;
        }
        if (!retry) {
            return true;
        }
    }
}

bool Game::runLoadGame() {
    const SaveSlots slots = saves.readSlots();
    ui.showSaveSlots(slots);
    bool hasSave = false;
    for (const SaveSlot& entry : slots) {
        if (entry.status == SaveSlotStatus::Ready) {
            hasSave = true;
            break;
        }
    }
    if (!hasSave) {
        ui.showMessage("没有可以读取的存档，请先新建存档。");
        return true;
    }

    int slot;
    while (ui.readSaveSlotChoice(slot)) {
        if (slot == 0) {
            return true;
        }
        const SaveSlot save = saves.readSlot(slot);
        if (save.status != SaveSlotStatus::Ready) {
            ui.showMessage("这个槽位的存档无法读取，请重新选择。");
            continue;
        }

        return runCampaign(slot, save.data);
    }
    return false;
}

bool Game::runCampaign(int slot, const SaveData& save) {
    auto player = createPlayer(save.profession, save.name);
    ui.showCharacterSummary(save.name, save.profession);

    const Battle battle;
    const int stageCount = static_cast<int>(stages.size());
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
    StageChoice choice;
    while (ui.readStageChoice(choice)) {
        if (choice == StageChoice::Back) {
            return StageResult::BackToMenu;
        }
        if (choice == StageChoice::Continue) {
            return StageResult::Continue;
        }

        int targetSlot = slot;
        bool saved;
        if (choice == StageChoice::SaveAs) {
            const CreateResult result = saves.createSlot(nextSave, targetSlot);
            if (result == CreateResult::Full) {
                ui.showMessage("存档槽已满，可以更新当前存档或继续游戏。");
                continue;
            }
            saved = result == CreateResult::Saved;
        } else {
            saved = saves.updateSlot(slot, nextSave);
        }

        if (saved) {
            ui.showMessage("已保存到槽位 " + std::to_string(targetSlot) + "，下次从第 "
                + std::to_string(nextSave.nextStage) + " 关开始。");
            return StageResult::BackToMenu;
        }
        ui.showMessage("保存失败，请检查存档目录后重试。");
    }
    return StageResult::InputEnded;
}
