# Game 无参构造
- 负责人为 Codex，状态为已完成。
- 修改 include/Game.hpp、src/Game.cpp、src/main.cpp 和配套文档。唯一调用点 main 与构造函数同步调整，保留 SaveManager 接口和工作目录下的 data 路径。
- 已同步上述源码及 docs/design.md、docs/interfaces.md。C++17 严格编译通过，在隔离目录新建存档、更新并重启读回第二关。两个可执行文件已更新，无遗留问题。
