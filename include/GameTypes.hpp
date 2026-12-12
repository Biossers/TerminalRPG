#pragma once

#include <algorithm>
#include <deque>
#include <string>
#include <utility>

struct Stats {
    int maxHp = 0;
    int maxMp = 0;
    int attack = 0;
    int defense = 0;
};

// 名字至少有一个非空格字符，控制字符会影响终端显示和存档格式。
inline bool isValidCharacterName(const std::string& name) {
    return name.find_first_not_of(' ') != std::string::npos
        && std::none_of(name.begin(), name.end(), [](unsigned char byte) {
            return byte < 32 || byte == 127;
        });
}

class BattleLog {
public:
    // 加一条行动记录，只保留最近六条。
    void add(std::string message) {
        if (messages.size() == 6) {
            messages.pop_front();
        }
        messages.push_back(std::move(message));
    }

    // 把已有记录交给界面显示。
    const std::deque<std::string>& entries() const {
        return messages;
    }

private:
    std::deque<std::string> messages;
};
