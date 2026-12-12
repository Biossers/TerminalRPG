# TerminalRPG

Windows 终端回合制 RPG，使用 C++17。创建战士、法师或牧师，通过三场普通战斗并挑战守关的灰烬领主。

## 开始游戏

在项目根目录的 PowerShell 中直接运行：

~~~powershell
chcp 936
.\build\TerminalRPG.exe
~~~

游戏使用当前目录下的 `data` 保存进度。也可以运行或双击项目根目录的 `Play.cmd`，它会切换到项目根目录并设置中文代码页。

进入游戏前，先选 `1` 新建存档或 `2` 读取存档，开档成功后进入战斗。

战斗按键如下。

| 按键 | 行动 |
| --- | --- |
| 1 | 普通攻击 |
| 2 / 3 | 当前职业的两项技能 |
| 4 | 防御 |
| 5 | 喝药水 |
| 6 | 查看双方状态，不消耗行动 |
| 0 | 撤退并返回主菜单 |

每轮先看敌人意图。战斗中按发生顺序显示最近六条行动，胜负结算时最新行动排在前面。进入下一关前会回满生命和法力、清除临时状态，并补足两瓶药水。

## 存档与读档

- 选 `1` 新建存档时，选职业并输入名字。程序会分配一个空槽号并把角色保存到第一关，保存成功后开战。
- 普通关获胜后，可以更新当前档或另存到新槽。新建和另存都会使用最小的空号。
- 每个槽位在 `data/` 下有自己的文件，比如 `save_1.txt`、`save_2.txt`。退出再启动，选 `2` 打开存档列表并输入槽号即可续玩。

项目怎么启动、战斗和存读档，以及答辩时的演示步骤，见[设计说明](docs/design.md)。

## 重新编译

在项目根目录的 PowerShell 中使用 MinGW g++ 编译全部源文件。项目源码使用 GBK。

~~~powershell
$sources = (Get-ChildItem .\src\*.cpp -File).FullName
g++ -std=c++17 -Wall -Wextra -pedantic -O2 -static -finput-charset=GBK -fexec-charset=GBK @sources -o build/TerminalRPG.exe
~~~

## 目录

| 路径 | 用途 |
| --- | --- |
| include/ | 类声明、角色只读接口和公共类型 |
| src/ | 各模块实现，main.cpp 为程序入口 |
| docs/ | 玩法设计、公共接口、项目进度 |
| build/ | Windows 可执行文件 |
| data/ | 按槽号保存的存档文件 |
