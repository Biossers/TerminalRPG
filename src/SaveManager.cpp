#include "../include/SaveManager.hpp"

#include "../include/Profession.hpp"

#include <filesystem>
#include <fstream>
#include <sstream>
#include <utility>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

namespace fs = std::filesystem;

fs::path slotPath(const std::string& directory, int slot) {
    return fs::path(directory) / ("save_" + std::to_string(slot) + ".txt");
}

const char* professionId(ProfessionChoice profession) {
    switch (profession) {
        case ProfessionChoice::Warrior: return "warrior";
        case ProfessionChoice::Mage: return "mage";
        case ProfessionChoice::Priest: return "priest";
        case ProfessionChoice::Back: return "";
    }
    return "";
}

ProfessionChoice readProfession(const std::string& value) {
    for (int id = 1; id <= professionCount; ++id) {
        const auto profession = static_cast<ProfessionChoice>(id);
        if (value == professionId(profession)) {
            return profession;
        }
    }
    return ProfessionChoice::Back;
}

bool readField(std::istream& input, const std::string& key, std::string& value) {
    std::string line;
    if (!std::getline(input, line)) {
        return false;
    }
    if (!line.empty() && line.back() == '\r') {
        line.pop_back();
    }

    // 只用第一个等号分隔，角色名里也可以有空格或等号。
    const auto separator = line.find('=');
    if (separator == std::string::npos || line.compare(0, separator, key) != 0) {
        return false;
    }
    value = line.substr(separator + 1);
    return true;
}

bool readSaveData(std::istream& input, SaveData& data) {
    std::string version;
    std::string profession;
    std::string nextStage;
    if (!readField(input, "version", version) || version != "1"
        || !readField(input, "name", data.name)
        || !readField(input, "profession", profession)
        || !readField(input, "nextStage", nextStage)) {
        return false;
    }

    data.profession = readProfession(profession);
    // 关卡只允许十进制数字，拒绝空格、符号、溢出和多余字段。
    if (nextStage.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    std::istringstream number(nextStage);
    std::string extra;
    return (number >> data.nextStage) && !std::getline(input, extra);
}

bool validSave(const SaveData& data, int stageCount) {
    return isValidCharacterName(data.name) && *professionId(data.profession) != '\0'
        && data.nextStage >= 1 && data.nextStage <= stageCount;
}

bool writeSaveData(const fs::path& path, const SaveData& data) {
    std::ofstream output(path, std::ios::binary);
    output << "version=1\n"
           << "name=" << data.name << '\n'
           << "profession=" << professionId(data.profession) << '\n'
           << "nextStage=" << data.nextStage << '\n';
    output.close();
    return static_cast<bool>(output);
}

fs::path makeTemporaryDirectory(const fs::path& savePath) {
    // 用创建目录来抢一个临时位置，两个进程同时保存也不会共用临时文件。
    for (int attempt = 1; attempt <= 100; ++attempt) {
        auto temporary = savePath;
        temporary += ".tmp-" + std::to_string(attempt);
        std::error_code error;
        if (fs::create_directory(temporary, error)) {
            return temporary;
        }
        if (error) {
            break;
        }
    }
    return {};
}

bool commitSave(const fs::path& temporary, const fs::path& destination, bool replace) {
#ifdef _WIN32
    const DWORD flags = replace ? MOVEFILE_REPLACE_EXISTING : 0;
    return MoveFileExW(temporary.c_str(), destination.c_str(), flags) != 0;
#else
    std::error_code error;
    if (!replace) {
        // 建新档时，目标一旦被占用，这一步就会失败并保留原档。
        fs::create_hard_link(temporary, destination, error);
    } else {
        fs::rename(temporary, destination, error);
    }
    return !error;
#endif
}

} // namespace

SaveManager::SaveManager(std::string directory, int stageCount)
    : directory(std::move(directory)), stageCount(stageCount) {}

SaveSlot SaveManager::readSlot(int slot) const {
    if (slot < 1 || slot > saveSlotCount) {
        return {slot, SaveSlotStatus::Unreadable};
    }

    const auto path = slotPath(directory, slot);
    std::error_code error;
    const auto status = fs::symlink_status(path, error);
    if (status.type() == fs::file_type::not_found) {
        return {slot, SaveSlotStatus::Empty};
    }
    if (error || !fs::is_regular_file(status)) {
        return {slot, SaveSlotStatus::Unreadable};
    }

    std::ifstream input(path, std::ios::binary);
    if (!input) {
        return {slot, SaveSlotStatus::Unreadable};
    }

    SaveData data;
    const bool parsed = readSaveData(input, data);
    if (input.bad()) {
        return {slot, SaveSlotStatus::Unreadable};
    }
    if (!parsed || !validSave(data, stageCount)) {
        return {slot, SaveSlotStatus::Damaged};
    }
    return {slot, SaveSlotStatus::Ready, std::move(data)};
}

SaveSlots SaveManager::readSlots() const {
    SaveSlots slots{};
    // 存档编号从 1 开始，数组下标从 0 开始。
    for (int number = 1; number <= saveSlotCount; ++number) {
        slots[number - 1] = readSlot(number);
    }
    return slots;
}

CreateResult SaveManager::createSlot(const SaveData& data, int& slot) const {
    bool unreadable = false;
    for (int number = 1; number <= saveSlotCount; ++number) {
        const SaveSlotStatus status = readSlot(number).status;
        // 损坏或读不到的文件也要保留，不能当成空槽。
        if (status == SaveSlotStatus::Unreadable) {
            unreadable = true;
        }
        if (status == SaveSlotStatus::Empty) {
            if (!writeSlot(number, data, false)) {
                return CreateResult::Failed;
            }
            slot = number;
            return CreateResult::Saved;
        }
    }
    return unreadable ? CreateResult::Failed : CreateResult::Full;
}

bool SaveManager::updateSlot(int slot, const SaveData& data) const {
    return readSlot(slot).status == SaveSlotStatus::Ready && writeSlot(slot, data, true);
}

bool SaveManager::writeSlot(int slot, const SaveData& data, bool replace) const {
    if (slot < 1 || slot > saveSlotCount || !validSave(data, stageCount)) {
        return false;
    }

    std::error_code error;
    fs::create_directories(directory, error);
    if (error) {
        return false;
    }

    const auto destination = slotPath(directory, slot);
    const auto temporaryDirectory = makeTemporaryDirectory(destination);
    if (temporaryDirectory.empty()) {
        return false;
    }
    const auto temporaryFile = temporaryDirectory / "save.txt";

    // 文件写完并关好之后才换正式档，失败时旧档还在原处。
    const bool saved = writeSaveData(temporaryFile, data)
        && commitSave(temporaryFile, destination, replace);
    fs::remove(temporaryFile, error);
    fs::remove(temporaryDirectory, error);
    return saved;
}
