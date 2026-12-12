#pragma once

#include <filesystem>
#include <optional>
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
    SaveManager(std::filesystem::path directory, int stageCount);

    // 槽号从 1 开始，扫描目录失败时 readSlots 返回空值。
    SaveSlot readSlot(int slot) const;
    std::optional<SaveSlots> readSlots() const;
    std::optional<int> createSlot(const SaveData& data) const;
    bool writeSlot(int slot, const SaveData& data, SaveWriteMode mode) const;

private:
    std::optional<std::vector<int>> findSlotNumbers() const;
    std::filesystem::path slotPath(int slot) const;

    std::filesystem::path directory;
    int stageCount;
};
