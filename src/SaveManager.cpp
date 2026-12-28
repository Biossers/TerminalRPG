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

bool readOldData(const std::string lines[], SaveData& data) {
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

bool readData(const std::string lines[], int count, SaveData& data) {
    if (count == 4) {
        return readOldData(lines, data);
    }
    int job;
    if (count != 3 || !readNumber(lines[1], job) || !readNumber(lines[2], data.nextStage)) {
        return false;
    }
    data.name = lines[0];
    data.profession = static_cast<ProfessionChoice>(job);
    return true;
}

} // namespace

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

    // 全部检查通过后再改调用者的数据。
    SaveData saved;
    if (file.bad() || !readData(lines, count, saved) || !isValid(saved)) {
        return false;
    }
    data = saved;
    return true;
}

bool SaveManager::createAt(int slot, const SaveData& data) const {
    // 选槽后还要创建角色，写入前再次确认空槽没有被占用。
    return isEmpty(slot) && write(slot, data);
}

int SaveManager::create(const SaveData& data) const {
    // 只查文件是否存在，坏档和打不开的文件也占用槽位。
    bool checkFailed = false;
    for (int slot = 1; slot <= saveSlotCount; ++slot) {
        const auto type = fileType(fileName(slot));
        if (type == fs::file_type::not_found) {
            return write(slot, data) ? slot : -1;
        }
        if (type != fs::file_type::regular) {
            checkFailed = true;
        }
    }
    return checkFailed ? -1 : 0;
}

bool SaveManager::update(int slot, const SaveData& data) const {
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
