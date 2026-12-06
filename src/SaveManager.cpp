#include "../include/SaveManager.hpp"

#include "../include/Profession.hpp"

#include <algorithm>
#include <charconv>
#include <fstream>
#include <limits>
#include <string_view>
#include <utility>

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

namespace {

namespace fs = std::filesystem;

int slotNumber(std::string fileName) {
#ifdef _WIN32
    // Windows 的文件名大小写通常是一样的，改过大小写的存档也能找到。
    for (char& letter : fileName) {
        if (letter >= 'A' && letter <= 'Z') {
            letter = static_cast<char>(letter - 'A' + 'a');
        }
    }
#endif
    constexpr std::string_view prefix = "save_";
    constexpr std::string_view suffix = ".txt";
    if (fileName.size() <= prefix.size() + suffix.size()
        || fileName.compare(0, prefix.size(), prefix) != 0
        || fileName.compare(fileName.size() - suffix.size(), suffix.size(), suffix) != 0) {
        return 0;
    }

    const char* first = fileName.data() + prefix.size();
    const char* last = fileName.data() + fileName.size() - suffix.size();
    int number = 0;
    const auto parsed = std::from_chars(first, last, number);
    // 只认正常编号，比如 save_4.txt。备份、临时文件和前面补 0 的名字都跳过。
    if (parsed.ec != std::errc{} || parsed.ptr != last || *first == '0' || number < 1) {
        return 0;
    }
    return number;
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

bool readField(std::istream& input, std::string_view key, std::string& value) {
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
    const char* end = nextStage.data() + nextStage.size();
    const auto parsed = std::from_chars(nextStage.data(), end, data.nextStage);
    return parsed.ec == std::errc{} && parsed.ptr == end
        && input.peek() == std::char_traits<char>::eof() && !input.bad();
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

bool commitSave(const fs::path& temporary, const fs::path& destination, SaveWriteMode mode) {
#ifdef _WIN32
    const DWORD flags = mode == SaveWriteMode::Update ? MOVEFILE_REPLACE_EXISTING : 0;
    return MoveFileExW(temporary.c_str(), destination.c_str(), flags) != 0;
#else
    std::error_code error;
    if (mode == SaveWriteMode::Create) {
        // 建新档时，目标一旦被占用，这一步就会失败并保留原档。
        fs::create_hard_link(temporary, destination, error);
    } else {
        fs::rename(temporary, destination, error);
    }
    return !error;
#endif
}

} // namespace

SaveManager::SaveManager(std::filesystem::path directory, int stageCount)
    : directory(std::move(directory)), stageCount(stageCount) {}

SaveSlot SaveManager::readSlot(int slot) const {
    if (slot < 1) {
        return {slot, SaveSlotStatus::Unreadable};
    }

    const auto path = slotPath(slot);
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

std::optional<std::vector<int>> SaveManager::findSlotNumbers() const {
    std::vector<int> numbers;
    std::error_code error;
    fs::directory_iterator entry(directory, error);
    if (error == std::errc::no_such_file_or_directory) {
        return numbers;
    }

    const fs::directory_iterator end;
    while (!error && entry != end) {
        const int number = slotNumber(entry->path().filename().u8string());
        if (number != 0) {
            numbers.push_back(number);
        }
        entry.increment(error);
    }
    if (error) {
        return std::nullopt;
    }

    std::sort(numbers.begin(), numbers.end());
    return numbers;
}

std::optional<SaveSlots> SaveManager::readSlots() const {
    const auto numbers = findSlotNumbers();
    if (!numbers) {
        return std::nullopt;
    }

    SaveSlots slots;
    slots.reserve(numbers->size());
    for (const int number : *numbers) {
        slots.push_back(readSlot(number));
    }
    return slots;
}

std::optional<int> SaveManager::createSlot(const SaveData& data) const {
    const auto numbers = findSlotNumbers();
    if (!numbers) {
        return std::nullopt;
    }

    // 从 1 往后找第一个空号，坏档对应的编号也算占用。
    int number = 1;
    for (const int used : *numbers) {
        if (used > number) {
            break;
        }
        if (used == number) {
            if (number == std::numeric_limits<int>::max()) {
                return std::nullopt;
            }
            ++number;
        }
    }

    if (!writeSlot(number, data, SaveWriteMode::Create)) {
        return std::nullopt;
    }
    return number;
}

bool SaveManager::writeSlot(int slot, const SaveData& data, SaveWriteMode mode) const {
    if (slot < 1 || !validSave(data, stageCount)) {
        return false;
    }

    std::error_code error;
    fs::create_directories(directory, error);
    if (error) {
        return false;
    }

    const auto destination = slotPath(slot);
    const auto temporaryDirectory = makeTemporaryDirectory(destination);
    if (temporaryDirectory.empty()) {
        return false;
    }
    const auto temporaryFile = temporaryDirectory / "save.txt";

    // 文件写完并关好之后才换正式档，失败时旧档还在原处。
    const bool saved = writeSaveData(temporaryFile, data)
        && commitSave(temporaryFile, destination, mode);
    fs::remove(temporaryFile, error);
    fs::remove(temporaryDirectory, error);
    return saved;
}

std::filesystem::path SaveManager::slotPath(int slot) const {
    return directory / ("save_" + std::to_string(slot) + ".txt");
}
