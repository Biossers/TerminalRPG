#pragma once

#include <string>
#include <array>

enum class ProfessionChoice;

struct SaveData {
    std::string name;
    ProfessionChoice profession{};
    int nextStage = 1;
};

enum class SaveSlotStatus {
    Empty,
    Ready,
    Damaged,
    Unreadable
};

struct SaveSlot {
    int number;
    SaveSlotStatus status;
    SaveData data{};
};

inline constexpr int saveSlotCount = 10;
using SaveSlots = std::array<SaveSlot, saveSlotCount>;

enum class CreateResult { Saved, Full, Failed };

class SaveManager {
public:
    SaveManager(std::string directory, int stageCount);

    SaveSlot readSlot(int slot) const;
    SaveSlots readSlots() const;

    // 新建只使用空槽，更新只写当前的有效存档。
    CreateResult createSlot(const SaveData& data, int& slot) const;
    bool updateSlot(int slot, const SaveData& data) const;

private:
    bool writeSlot(int slot, const SaveData& data, bool replace) const;

    std::string directory;
    int stageCount;
};
