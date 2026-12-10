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
    // 传入存档目录和关卡总数，读档时用总数检查关卡编号。
    SaveManager(std::filesystem::path directory, int stageCount);

    // 看一个槽是空的、能读取，还是出了问题。槽号从 1 开始。
    SaveSlot readSlot(int slot) const;

    // 按槽号列出已经建过的档。扫描目录失败时返回空值。
    std::optional<SaveSlots> readSlots() const;

    // 找最小的空槽号并写入。建档成功才返回这个槽号。
    std::optional<int> createSlot(const SaveData& data) const;

    // Create 只写空槽，Update 可更新当前槽。写成功才返回 true。
    bool writeSlot(int slot, const SaveData& data, SaveWriteMode mode) const;

private:
    std::optional<std::vector<int>> findSlotNumbers() const;
    std::filesystem::path slotPath(int slot) const;

    std::filesystem::path directory;
    int stageCount;
};
