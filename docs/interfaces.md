# 公共接口约定

## 菜单与流程

| 接口 | 调用约定 |
| --- | --- |
| Game::Game() | 无参构造，使用当前工作目录下的 `data` 和关卡总数初始化存档管理器。 |
| Game::run() | 控制主菜单、存读档、关卡和结算。新游戏先创建角色，再选槽并保存，写入成功才进入战斗。 |
| ConsoleUI::mainMenu() | 返回 1 开始新游戏、2 读取存档、3 说明或 0 退出。 |
| ConsoleUI::showSaveSlots(const std::vector<SaveSlot>& slots) | 按顺序显示全部槽位，标明空槽、不可读档或角色、职业和进度。 |
| ConsoleUI::readSaveSlot() | 返回 1 到 10 号槽位或 0 返回。Game 再检查所选文件。 |
| ConsoleUI::confirmSaveSlot(int slot) | 显示目标槽号，1 确认选择，0 重选，输入结束返回 -1。可读档还需确认覆盖。 |
| ConsoleUI::confirmOverwrite(int slot, const SaveData& data) | 显示原进度，1 确认覆盖，0 重选槽位。 |
| ConsoleUI::professionMenu() | 返回职业编号或 0 返回。Game 单独处理返回和输入结束，仅将 1 到 3 转成 ProfessionChoice。 |
| ConsoleUI::confirmProfession(const Player&) | 显示职业属性和两项技能，返回 1 确认或 0 重新选择。 |
| ConsoleUI::readCharacterName() | 按行读取并保留首尾及内部空格。空行或只有普通空格时重输。输入结束时返回空字符串。 |
| ConsoleUI::battleMenu(const Player&) | 返回 Battle.hpp 定义的 BattleAction。0 对应 Quit，输入结束对应 InputEnded。 |
| ConsoleUI::showCharacterDetails(const Character&) | 显示一个角色的名字、攻击、防御和状态，玩家和敌人共用。 |
| ConsoleUI::stageMenu() | 返回 1 继续、2 保存游戏或 0 返回主菜单。保存成功或取消选槽后，Game 再次显示关间菜单。 |
| ConsoleUI::saveRetryMenu() | 保存失败后返回 1 重试或 0 返回。 |

数字菜单直接返回选项，输入结束时返回 -1。手动输入负数、越界数字或同一行的多余字符都会提示重新输入。

## 存档

| 接口 | 调用约定 |
| --- | --- |
| SaveManager(directory, stageCount) | 传入字符串形式的存档目录和关卡总数，由文件模块校验关卡范围。 |
| SaveManager::getSaveSlot(int slot) | 查询单个槽位的最新状态和数据，越界返回 Unreadable。 |
| SaveManager::getSaveSlots() | 按编号返回十个 SaveSlot，每项包含 number、state 和 data。仅 SlotState::Valid 时使用 data，Empty 表示空槽，Unreadable 表示损坏或无法读取。 |
| SaveManager::load(int slot, SaveData& data) | 读取并校验存档。成功时填入 data，失败时返回 false 并保留 data 的原值。 |
| SaveManager::save(int slot, const SaveData& data) | 由 Game 负责覆盖确认。校验槽号和进度后写入文件。成功返回 true。 |

槽号范围为 1 到 10。损坏或无法读取的文件仍占用对应槽位。`SaveData` 包含名字、职业和下一关编号。每个新文件按顺序写入三行，分别为角色名、职业编号和下一关编号。职业编号为 1 战士、2 法师、3 牧师。多行、缺行、角色名为空或仅含普通空格均视为无效存档。

## 角色与技能

| 接口 | 调用约定 |
| --- | --- |
| Character::getHp()、getMaxHp()、getMp()、getMaxMp() | 只读查询生命和法力的当前值或上限，返回 int。 |
| Character::getAttack()、getDefense()、getShield()、getBurnRounds() | 只读查询攻击、防御、护盾和灼烧剩余次数，返回 int。 |
| Character::getName() | 只读查询名字，返回有效期随角色对象的 const std::string&。 |
| Character(const std::string&, const Stats&) | 保存角色名和基础属性的副本，将负属性修正为零，初始生命和法力取各自上限。 |
| Character::calculatePhysicalDamage(int power) const | 由受击者扣除防御，返回至少 1 点物理伤害。 |
| Character::takeDamage(int, bool ignoreShield = false) | 返回实际扣除的生命。默认先扣护盾，灼烧可以绕过护盾。 |
| Character::heal(int)、spendMana(int) | 治疗返回实际恢复生命，扣法力成功返回 true。 |
| Character::gainShield(int)、clearShield() | 新护盾与现有护盾取较大值；有效行动开始时清除旧护盾。 |
| Character::applyBurn(int)、tickBurn() | 施加或刷新两次灼烧；结算返回实际扣除的生命。 |
| Warrior、Mage、Priest | 构造函数均以 const std::string& 接收角色名，允许从 std::string 隐式转换。 |
| createPlayer(ProfessionChoice, const std::string&) | 由职业模块创建玩家，供职业预览、新建和读档共用。 |
| getProfessionInfo(ProfessionChoice) | 返回职业配置表中对应的 const ProfessionInfo&，包括职业名、初始属性和玩法特点。非法编号抛出 std::out_of_range。 |
| Player 构造函数 | 受保护的构造函数，以常量引用接收名字和 ProfessionInfo，由具体职业调用。 |
| Player::getProfessionName() | 返回玩家持有的职业名，只读引用在玩家存活期间有效。 |
| Player::getSkill(int) | 纯虚函数。各职业按 0、1 返回第一、第二个技能成员的 const Skill&，引用在角色存活期间有效。其他下标抛出 std::out_of_range。 |
| Player::usePotion()、rest() | 尝试喝药并返回恢复量；关间休整回满状态和药水。 |
| Skill::getName()、getDescription()、getManaCost() | 名称和描述以 const std::string& 返回，引用在技能对象存活期间有效。法力消耗按 int 返回。 |
| std::string Skill::apply(Character&, Character&) | Battle 扣费后按顺序传入施法者和敌人。apply() 对施法者施加护盾或治疗，对敌人造成伤害，并返回效果说明，多条记录用换行符分隔。 |
| Enemy::planAction(unsigned int) const | 按从 1 开始的回合编号，返回当前敌人意图。 |

## 战斗

Battle::Battle(const ConsoleUI& ui) 保存 Game 界面的常引用，界面须在 Battle 使用期间保持有效。

Battle::run(int, const std::string&, Player&, Enemy&) 接收关卡编号、关卡名称、玩家和敌人，以引用使用对象。返回胜利、战败或撤退。输入结束时返回 BattleResult::InputEnded。

dealDamage() 扣除护盾和生命后返回伤害说明。Battle::run() 每场开始清空记录，私有函数 addMessage() 按行保存最近六条。两个界面函数通过 const std::vector<std::string>& 读取记录。ConsoleUI::showBattleState 按原顺序显示日志，ConsoleUI::showBattleSummary 复制并反转记录，把最新行动显示在前。
