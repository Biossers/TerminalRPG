#include "../include/Game.hpp"

#ifdef _WIN32
#include <array>
#include <windows.h>
#endif

namespace {

std::filesystem::path findSaveDirectory(const char* executable) {
    std::filesystem::path path;
#ifdef _WIN32
    // 用程序自己的位置找存档目录，换一个终端目录启动也能读到同一份档。
    std::array<wchar_t, 32768> buffer;
    const auto length = GetModuleFileNameW(nullptr, buffer.data(), buffer.size());
    if (length > 0 && length < buffer.size()) {
        path = std::filesystem::path(buffer.data(), buffer.data() + length);
    }
#endif
    if (path.empty()) {
        path = std::filesystem::absolute(executable);
    }

    auto directory = path.parent_path();
    if (directory.filename() == "build") {
        directory = directory.parent_path();
    }
    return directory / "data";
}

} // namespace

int main(int argc, char* argv[]) {
    const char* executable = argc > 0 ? argv[0] : "TerminalRPG.exe";
    Game game(findSaveDirectory(executable));
    game.run();
}
