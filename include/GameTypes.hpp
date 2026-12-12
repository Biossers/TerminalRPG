#pragma once

#include <string>
#include <utility>
#include <vector>

struct Stats {
    int maxHp = 0;
    int maxMp = 0;
    int attack = 0;
    int defense = 0;
};

// 名字至少有一个非空格字符，控制字符会影响终端显示和存档格式。
inline bool isValidCharacterName(const std::string& name) {
    bool hasNonSpace = false;
    for (unsigned char byte : name) {
        if (byte < 32 || byte == 127) {
            return false;
        }
        if (byte != ' ') {
            hasNonSpace = true;
        }
    }
    return hasNonSpace;
}

class BattleLog {
public:
    void add(std::string message) {
        messages.push_back(std::move(message));
        if (messages.size() > maxEntries) {
            messages.erase(messages.begin());
        }
    }

    const std::vector<std::string>& entries() const {
        return messages;
    }

private:
    static constexpr int maxEntries = 6;
    std::vector<std::string> messages;
};
