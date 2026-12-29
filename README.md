# TerminalRPG

Windows 终端回合制 RPG，使用 C++17。创建战士、法师或牧师，挑战十个关卡。第四关的灰烬领主守着王座密道，第十关的熔心巨龙守着深渊熔炉。

## 开始游戏

在项目根目录的 PowerShell 中直接运行：

~~~powershell
chcp 936
.\build\TerminalRPG.exe
~~~

游戏使用当前目录下的 `data` 保存进度。从项目根目录启动，才会使用项目里的存档。

进入游戏前，先选 `1` 开始新游戏或 `2` 读取存档，开档成功后进入战斗。

生命值用纯文本血条和数字显示。战斗按键如下。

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

- 选 `1` 开始新游戏，先选职业并输入名字，再选槽位。选槽时按 `0` 返回主菜单，本次角色不会保存。输入槽号后按 `1` 确认选择，按 `0` 重选。已有存档还会显示原角色和进度，再按 `1` 确认覆盖，按 `0` 重选。创建角色并保存成功后才替换原进度，从第一关开战。
- 前九关获胜后选 `2` 保存游戏，查看全部十个槽位并输入槽号。按 `1` 确认槽位或 `0` 重选。空槽确认后保存，已有存档需再次确认覆盖，坏档不可覆盖。保存成功或取消选槽都会回到关间菜单。按 `1` 继续，按 `2` 再次保存，按 `0` 返回主菜单。
- 每个槽位在 `data/` 下有自己的文件，比如 `save_1.txt`、`save_2.txt`。退出再启动，选 `2` 打开存档列表并输入槽号即可续玩。损坏的存档仍占用槽位。超过 10 号的旧档保留在磁盘上，游戏不会列出或改写它们。

项目怎么启动、战斗和存读档，以及答辩时的演示步骤，见[设计说明](docs/design.md)。

新存档每行记录一项内容。例如，角色小明选了战士，下次进入第 2 关，文件内容如下。

~~~text
小明
1
2
~~~

第二行的职业编号为 1 战士、2 法师、3 牧师。游戏只读取三行存档。

同一时间只运行一个游戏实例来保存进度。若保存被中断并留下同槽的 `save_编号.txt.tmp`，先退出游戏并把该临时文件移到其他目录备份，再重试保存。

## 重新编译

在项目根目录的 PowerShell 中使用 MinGW g++ 编译全部源文件。项目源码使用 GBK。

~~~powershell
$sources = (Get-ChildItem .\src\*.cpp -File).FullName
g++ -std=c++17 -Wall -Wextra -pedantic -O2 -static -finput-charset=GBK -fexec-charset=GBK @sources -o build/TerminalRPG.exe
~~~

## 独立角色测试

在项目根目录的 PowerShell 中执行以下命令。测试有自己的 main 函数，只链接所需的游戏模块，不会读写存档。

~~~powershell
chcp 936
g++ -std=c++17 -Wall -Wextra -Werror -pedantic -static -finput-charset=GBK -fexec-charset=GBK tests/testCharacter.cpp src/Character.cpp src/Player.cpp src/Profession.cpp src/Skill.cpp -o build/testCharacter.exe
.\build\testCharacter.exe
~~~

测试用 `assert` 检查基础属性、治疗上限、护盾、灼烧、药水、休整以及各职业的技能顺序和越界处理。请保持断言开启，编译时不要添加 `-DNDEBUG`。

## 目录

| 路径 | 用途 |
| --- | --- |
| include/ | 类声明、角色只读接口和公共类型 |
| src/ | 各模块实现，main.cpp 为程序入口 |
| tests/ | 独立的角色与技能测试 |
| docs/ | 玩法设计、公共接口、项目进度 |
| build/ | Windows 可执行文件 |
| data/ | 按槽号保存的存档文件 |
