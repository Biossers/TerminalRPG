#pragma once

#include <string>
#include <vector>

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

using SaveSlots = std::vector<SaveSlot>;

enum class SaveWriteMode {
    Create,
    Update
};

class SaveManager {
public:
    SaveManager(std::string directory, int stageCount);

    // 槽号从 1 开始，扫描目录失败时 readSlots 返回 false。
    SaveSlot readSlot(int slot) const;
    bool readSlots(SaveSlots& slots) const;
    bool createSlot(const SaveData& data, int& slot) const;
    bool writeSlot(int slot, const SaveData& data, SaveWriteMode mode) const;

private:
    bool findSlotNumbers(std::vector<int>& numbers) const;

    std::string directory;
    int stageCount;
};
