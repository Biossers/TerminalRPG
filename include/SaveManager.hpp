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
    SaveManager(const std::string& directory, int stageCount);  // 设置存档目录和关卡总数。

    SaveSlot getSaveSlot(int slot) const;  // 查询指定槽位的当前状态和进度。
    std::vector<SaveSlot> getSaveSlots() const;  // 按槽号列出所有存档的状态和进度。
    bool load(int slot, SaveData& data) const;  // 读取指定存档，失败时保留原数据。

    bool save(int slot, const SaveData& data) const;  // 写入指定槽位，调用前由 Game 确认覆盖。

private:
    bool isEmpty(int slot) const;  // 判断指定槽位是否为空。
    std::string fileName(int slot) const;  // 根据槽号生成存档路径。
    bool isValid(const SaveData& data) const;  // 检查角色名、职业和关卡是否有效。

    std::string directory;
    int stageCount;
};
