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

Game::Game(const std::filesystem::path& saveDirectory)
    : saves(saveDirectory, static_cast<int>(stages.size())) {}

void Game::run() {
    while (const auto choice = ui.readMainMenuChoice()) {
        switch (*choice) {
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
    while (const auto profession = ui.readProfessionChoice()) {
        if (*profession == ProfessionChoice::Back) {
            return true;
        }

        const auto confirmed = ui.confirmProfession(*profession);
        if (!confirmed) {
            return false;
        }
        if (!*confirmed) {
            continue;
        }

        const auto name = ui.readCharacterName();
        if (!name) {
            return false;
        }

        const SaveData save{*name, *profession, 1};
        const auto slot = createSave(save);
        if (!slot) {
            return false;
        }
        if (*slot == 0) {
            return true;
        }

        auto player = createPlayer(save.profession, save.name);
        ui.showCharacterSummary(save.name, save.profession);
        return runCampaign(*player, *slot, save);
    }

    return false;
}

bool Game::runLoadGame() {
    const auto slots = saves.readSlots();
    if (!slots) {
        ui.showMessage("无法查看存档目录。");
        return true;
    }

    ui.showSaveSlots(*slots);
    const bool hasSave = std::any_of(slots->begin(), slots->end(),
        [](const SaveSlot& slot) { return slot.status == SaveSlotStatus::Ready; });
    if (!hasSave) {
        ui.showMessage("没有可以读取的存档，请先新建存档。");
        return true;
    }

    while (const auto slot = ui.readSaveSlotChoice(slots->back().number)) {
        if (*slot == 0) {
            return true;
        }
        const auto save = saves.readSlot(*slot);
        if (save.status != SaveSlotStatus::Ready) {
            ui.showMessage("这个槽位的存档无法读取，请重新选择。");
            continue;
        }

        auto player = createPlayer(save.data.profession, save.data.name);
        ui.showCharacterSummary(save.data.name, save.data.profession);
        return runCampaign(*player, *slot, save.data);
    }
    return false;
}

std::optional<int> Game::createSave(const SaveData& save) const {
    while (true) {
        const auto slot = saves.createSlot(save);
        if (slot) {
            ui.showMessage("已新建存档 " + std::to_string(*slot) + "。");
            return slot;
        }

        ui.showMessage("建档失败，请检查存档目录后重试。");
        const auto retry = ui.readSaveRetry();
        if (!retry) {
            return std::nullopt;
        }
        if (!*retry) {
            return 0;
        }
    }
}

bool Game::runCampaign(Player& player, int slot, const SaveData& save) {
    const Battle battle;
    const int stageCount = static_cast<int>(stages.size());
    for (int stageNumber = save.nextStage; stageNumber <= stageCount; ++stageNumber) {
        const auto& stage = stages[stageNumber - 1];
        Enemy enemy(stage.enemyName, stage.stats, stage.pattern);
        const auto result = battle.run(stageNumber, stage.name, player, enemy, ui);
        if (!result) {
            return false;
        }

        if (*result == BattleResult::Defeat) {
            ui.showMessage("战斗失败，返回主菜单。");
            return true;
        }
        if (*result == BattleResult::Retreated) {
            ui.showMessage("已撤退，返回主菜单。");
            return true;
        }

        if (stageNumber == stageCount) {
            ui.showMessage(std::string("通关！") + getValue<CharacterField::Name>(player)
                + "击败了灰烬领主，完成全部四关。");
            return true;
        }

        ui.showMessage(std::string("战斗胜利，已通过") + stage.name + "。");
        const SaveData nextSave{save.name, save.profession, stageNumber + 1};
        const auto next = handleStageVictory(slot, nextSave);
        if (!next) {
            return false;
        }
        if (!*next) {
            return true;
        }

        player.rest();
    }

    return true;
}

std::optional<bool> Game::handleStageVictory(int slot, const SaveData& nextSave) const {
    while (const auto choice = ui.readStageChoice()) {
        if (*choice == StageChoice::Back || *choice == StageChoice::Continue) {
            return *choice == StageChoice::Continue;
        }

        std::optional<int> targetSlot;
        if (*choice == StageChoice::SaveAs) {
            targetSlot = saves.createSlot(nextSave);
        } else if (saves.writeSlot(slot, nextSave, SaveWriteMode::Update)) {
            targetSlot = slot;
        }

        if (targetSlot) {
            ui.showMessage("已保存到槽位 " + std::to_string(*targetSlot) + "，下次从第 "
                + std::to_string(nextSave.nextStage) + " 关开始。");
            return false;
        }
        ui.showMessage("保存失败，请检查存档目录后重试。");
    }
    return std::nullopt;
}
