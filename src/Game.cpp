#include "../include/Game.hpp"

#include "../include/Battle.hpp"
#include "../include/Enemy.hpp"
#include "../include/Profession.hpp"

#include <algorithm>
#include <array>
#include <memory>
#include <stdexcept>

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

std::unique_ptr<Player> createPlayer(ProfessionChoice profession, const std::string& name) {
    switch (profession) {
        case ProfessionChoice::Warrior:
            return std::make_unique<Warrior>(name);
        case ProfessionChoice::Mage:
            return std::make_unique<Mage>(name);
        case ProfessionChoice::Priest:
            return std::make_unique<Priest>(name);
        case ProfessionChoice::Back:
            break;
    }
    throw std::invalid_argument("Unknown profession");
}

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
        if (!ui.confirmProfession(profession, confirmed)) {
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
        int slot;
        if (!createSave(save, slot)) {
            return false;
        }
        if (slot == 0) {
            return true;
        }

        return runCampaign(slot, save);
    }

    return false;
}

bool Game::runLoadGame() {
    SaveSlots slots;
    if (!saves.readSlots(slots)) {
        ui.showMessage("无法查看存档目录。");
        return true;
    }

    ui.showSaveSlots(slots);
    const bool hasSave = std::any_of(slots.begin(), slots.end(),
        [](const SaveSlot& slot) { return slot.status == SaveSlotStatus::Ready; });
    if (!hasSave) {
        ui.showMessage("没有可以读取的存档，请先新建存档。");
        return true;
    }

    int slot;
    while (ui.readSaveSlotChoice(slots.back().number, slot)) {
        if (slot == 0) {
            return true;
        }
        const auto save = saves.readSlot(slot);
        if (save.status != SaveSlotStatus::Ready) {
            ui.showMessage("这个槽位的存档无法读取，请重新选择。");
            continue;
        }

        return runCampaign(slot, save.data);
    }
    return false;
}

bool Game::createSave(const SaveData& save, int& slot) const {
    while (true) {
        if (saves.createSlot(save, slot)) {
            ui.showMessage("已新建存档 " + std::to_string(slot) + "。");
            return true;
        }

        ui.showMessage("建档失败，请检查存档目录后重试。");
        bool retry;
        if (!ui.readSaveRetry(retry)) {
            return false;
        }
        if (!retry) {
            slot = 0;
            return true;
        }
    }
}

bool Game::runCampaign(int slot, const SaveData& save) {
    auto player = createPlayer(save.profession, save.name);
    ui.showCharacterSummary(save.name, save.profession);

    const Battle battle;
    const int stageCount = static_cast<int>(stages.size());
    for (int stageNumber = save.nextStage; stageNumber <= stageCount; ++stageNumber) {
        const auto& stage = stages[stageNumber - 1];
        Enemy enemy(stage.enemyName, stage.stats, stage.pattern);
        const auto result = battle.run(stageNumber, stage.name, *player, enemy, ui);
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
        const auto next = handleStageVictory(slot, nextSave);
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
            saved = saves.createSlot(nextSave, targetSlot);
        } else {
            saved = saves.writeSlot(slot, nextSave, SaveWriteMode::Update);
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
