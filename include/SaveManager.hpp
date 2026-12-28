#pragma once

#include <string>

enum class ProfessionChoice;

struct SaveData {
    std::string name;
    ProfessionChoice profession{};
    int nextStage = 1;
};

inline constexpr int saveSlotCount = 10;

class SaveManager {
public:
    SaveManager(const std::string& directory, int stageCount);

    bool isEmpty(int slot) const;
    bool load(int slot, SaveData& data) const;

    bool createAt(int slot, const SaveData& data) const;

    // 另存成功返回槽号，0 表示已满，-1 表示检查或写入失败。
    int create(const SaveData& data) const;
    bool update(int slot, const SaveData& data) const;

private:
    std::string fileName(int slot) const;
    bool isValid(const SaveData& data) const;
    bool write(int slot, const SaveData& data) const;

    std::string directory;
    int stageCount;
};
