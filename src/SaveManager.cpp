#include "../include/SaveManager.hpp"

#include "../include/Profession.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

SaveManager::SaveManager(const std::string& directory, int stageCount)
    : directory(directory), stageCount(stageCount) {}

std::string SaveManager::fileName(int slot) const {
    return directory + "/save_" + std::to_string(slot) + ".txt";
}

bool SaveManager::isValid(const SaveData& data) const {
    const int job = static_cast<int>(data.profession);
    return isValidCharacterName(data.name) && job >= 1 && job <= professionCount
        && data.nextStage >= 1 && data.nextStage <= stageCount;
}

SaveSlot SaveManager::readSlot(int slot) const {
    if (slot < 1 || slot > saveSlotCount) {
        return {slot, SaveSlotStatus::Unreadable};
    }

    // 只有文件不存在时才算空槽，打不开的文件不能被新档覆盖。
    const std::string path = fileName(slot);
    std::error_code error;
    const auto status = fs::symlink_status(path, error);
    if (status.type() == fs::file_type::not_found) {
        return {slot, SaveSlotStatus::Empty};
    }
    if (error || !fs::is_regular_file(status)) {
        return {slot, SaveSlotStatus::Unreadable};
    }

    std::ifstream file(path, std::ios::binary);
    if (!file) {
        return {slot, SaveSlotStatus::Unreadable};
    }
    SaveData data;
    const bool success = readData(file, data);
    if (file.bad()) {
        return {slot, SaveSlotStatus::Unreadable};
    }
    if (!success || !isValid(data)) {
        return {slot, SaveSlotStatus::Damaged};
    }
    return {slot, SaveSlotStatus::Ready, data};
}

bool SaveManager::readData(std::istream& file, SaveData& data) const {
    // 按行读取，保留名字中的空格。第四行只用于兼容旧档。
    std::string lines[4];
    std::string line;
    int count = 0;
    while (std::getline(file, line)) {
        if (count == 4) {
            return false;
        }
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines[count++] = line;
    }

    if (count == 4) {
        return readOldData(lines, data);
    }
    if (count != 3) {
        return false;
    }
    data.name = lines[0];
    int job;
    if (!readNumber(lines[1], job) || !readNumber(lines[2], data.nextStage)) {
        return false;
    }
    data.profession = static_cast<ProfessionChoice>(job);
    return true;
}

bool SaveManager::readNumber(const std::string& text, int& number) const {
    // 排除空行、负数和数字后的多余字符，字符串流负责检查整数溢出。
    if (text.empty() || text.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    std::istringstream input(text);
    input >> number;
    return !input.fail();
}

bool SaveManager::readOldData(const std::string lines[], SaveData& data) const {
    if (lines[0] != "version=1" || lines[1].find("name=") != 0
        || lines[3].find("nextStage=") != 0) {
        return false;
    }
    data.name = lines[1].substr(5);
    if (lines[2] == "profession=warrior") {
        data.profession = ProfessionChoice::Warrior;
    } else if (lines[2] == "profession=mage") {
        data.profession = ProfessionChoice::Mage;
    } else if (lines[2] == "profession=priest") {
        data.profession = ProfessionChoice::Priest;
    } else {
        return false;
    }
    return readNumber(lines[3].substr(10), data.nextStage);
}

SaveSlots SaveManager::readSlots() const {
    SaveSlots slots{};
    for (int i = 0; i < saveSlotCount; ++i) {
        slots[i] = readSlot(i + 1);
    }
    return slots;
}

CreateResult SaveManager::createSlot(const SaveData& data, int& slot) const {
    bool unreadable = false;
    for (int i = 1; i <= saveSlotCount; ++i) {
        const SaveSlotStatus status = readSlot(i).status;
        if (status == SaveSlotStatus::Unreadable) {
            unreadable = true;
        }
        if (status == SaveSlotStatus::Empty) {
            if (!writeSlot(i, data)) {
                return CreateResult::Failed;
            }
            slot = i;
            return CreateResult::Saved;
        }
    }
    return unreadable ? CreateResult::Failed : CreateResult::Full;
}

bool SaveManager::updateSlot(int slot, const SaveData& data) const {
    return readSlot(slot).status == SaveSlotStatus::Ready && writeSlot(slot, data);
}

bool SaveManager::writeSlot(int slot, const SaveData& data) const {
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
    if (fs::symlink_status(temp, error).type() != fs::file_type::not_found) {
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
