#pragma once

#include <array>
#include <iosfwd>
#include <string>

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
    SaveManager(const std::string& directory, int stageCount);

    SaveSlot readSlot(int slot) const;
    SaveSlots readSlots() const;

    // 新建只使用空槽，更新只写当前的有效存档。
    CreateResult createSlot(const SaveData& data, int& slot) const;
    bool updateSlot(int slot, const SaveData& data) const;

private:
    std::string fileName(int slot) const;
    bool isValid(const SaveData& data) const;
    bool readData(std::istream& file, SaveData& data) const;
    bool readNumber(const std::string& text, int& number) const;
    bool readOldData(const std::string lines[], SaveData& data) const;
    bool writeSlot(int slot, const SaveData& data) const;

    std::string directory;
    int stageCount;
};
