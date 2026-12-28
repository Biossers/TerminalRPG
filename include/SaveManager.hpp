#pragma once

#include <string>
#include <vector>

enum class ProfessionChoice;

struct SaveData {
    std::string name;
    ProfessionChoice profession{};
    int nextStage = 1;
};

inline constexpr int saveSlotCount = 10;

enum class SlotState { Empty, Valid, Unreadable };

struct SaveSlot {
    int number;
    SlotState state;
    SaveData data;  // 只有可读槽位才有有效的角色和进度。
};

class SaveManager {
public:
    SaveManager(const std::string& directory, int stageCount);

    std::vector<SaveSlot> getSaveSlots() const;
    bool load(int slot, SaveData& data) const;

    // 只有玩家确认过覆盖时，才允许写入已有的可读存档。
    bool save(int slot, const SaveData& data, bool overwriteConfirmed) const;

private:
    bool isEmpty(int slot) const;
    std::string fileName(int slot) const;
    bool isValid(const SaveData& data) const;
    bool write(int slot, const SaveData& data) const;

    std::string directory;
    int stageCount;
};
