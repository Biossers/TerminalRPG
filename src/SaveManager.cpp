#include "../include/SaveManager.hpp"

#include "../include/Profession.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace {

fs::file_type fileType(const std::string& path) {
    std::error_code error;
    return fs::symlink_status(path, error).type();
}

bool readNumber(const std::string& text, int& number) {
    // 排除空行、负数和数字后的多余字符，字符串流负责检查整数溢出。
    if (text.empty() || text.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    std::istringstream input(text);
    input >> number;
    return !input.fail();
}

} // namespace

SaveManager::SaveManager(const std::string& directory, int stageCount)
    : directory(directory), stageCount(stageCount) {}

std::string SaveManager::fileName(int slot) const {
    return directory + "/save_" + std::to_string(slot) + ".txt";
}

bool SaveManager::isValid(const SaveData& data) const {
    const int job = static_cast<int>(data.profession);
    return data.name.find_first_not_of(' ') != std::string::npos
        && job >= 1 && job <= professionCount
        && data.nextStage >= 1 && data.nextStage <= stageCount;
}

std::vector<SaveSlot> SaveManager::getSaveSlots() const {
    std::vector<SaveSlot> slots;
    for (int number = 1; number <= saveSlotCount; ++number) {
        SaveSlot slot{number, SlotState::Unreadable, {}};
        if (load(number, slot.data)) {
            slot.state = SlotState::Valid;
        } else if (isEmpty(number)) {
            slot.state = SlotState::Empty;
        }
        slots.push_back(slot);
    }
    return slots;
}

bool SaveManager::isEmpty(int slot) const {
    return slot >= 1 && slot <= saveSlotCount
        && fileType(fileName(slot)) == fs::file_type::not_found;
}

bool SaveManager::load(int slot, SaveData& data) const {
    if (slot < 1 || slot > saveSlotCount) {
        return false;
    }
    const std::string path = fileName(slot);
    if (fileType(path) != fs::file_type::regular) {
        return false;
    }
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        return false;
    }

    // 固定三行，按行读取可以保留角色名中的空格。
    std::string lines[3];
    for (auto& line : lines) {
        if (!std::getline(file, line)) {
            return false;
        }
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
    }

    std::string extra;
    int job;
    int nextStage;
    if (std::getline(file, extra) || file.bad()
        || !readNumber(lines[1], job) || !readNumber(lines[2], nextStage)) {
        return false;
    }

    const SaveData saved{lines[0], static_cast<ProfessionChoice>(job), nextStage};
    if (!isValid(saved)) {
        return false;
    }
    data = saved;
    return true;
}

bool SaveManager::save(int slot, const SaveData& data, bool overwriteConfirmed) const {
    // 重试时也要检查槽位，避免原本的空槽已被占用。
    if (!overwriteConfirmed) {
        return isEmpty(slot) && write(slot, data);
    }

    SaveData current;
    return load(slot, current) && write(slot, data);
}

bool SaveManager::write(int slot, const SaveData& data) const {
    if (!isValid(data)) {
        return false;
    }
    std::error_code error;
    fs::create_directories(directory, error);
    if (error) {
        return false;
    }

    // 先写完三行，再替换正式文件。已有临时文件时保留它并报告失败。
    const std::string path = fileName(slot);
    const std::string temp = path + ".tmp";
    if (fileType(temp) != fs::file_type::not_found) {
        return false;
    }
    std::ofstream file(temp);
    if (!file) {
        return false;
    }
    file << data.name << '\n'
         << static_cast<int>(data.profession) << '\n'
         << data.nextStage << '\n';
    file.close();
    if (file) {
        fs::rename(temp, path, error);
        if (!error) {
            return true;
        }
    }
    fs::remove(temp, error);
    return false;
}
