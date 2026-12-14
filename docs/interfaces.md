# 公共接口约定

## 菜单与流程

| 接口 | 调用约定 |
| --- | --- |
| Game::run() | 控制主菜单、角色创建、存读档、关卡和结算。 |
| ConsoleUI::readMainMenuChoice(MainMenuChoice&) | 写入主菜单选项。1 新建存档、2 读取存档、3 说明、0 退出。 |
| ConsoleUI::showSaveSlots(const SaveSlots&) | 显示每个槽位的角色、下一关或文件状态。 |
| ConsoleUI::readSaveSlotChoice(int&) | 接受 1 到 10 号槽位，0 返回。选中的文件由 `Game` 交给存档模块校验。 |
| ConsoleUI::readProfessionChoice(ProfessionChoice&) | 写入 Back 或一个有效职业。 |
| ConsoleUI::confirmProfession(const Player&, bool& confirmed) | 从预览角色读取职业属性和两项技能，confirmed 为 true 表示确认，为 false 表示返回。 |
| ConsoleUI::readCharacterName(std::string&) | 写入去除首尾空白后的非空名字。 |
| ConsoleUI::readBattleAction(const Player&, BattleAction&) | 读取普通攻击、技能、防御、药水、查看状态或撤退。 |
| ConsoleUI::readStageChoice(StageChoice&) | 写入继续、更新当前档、另存到新槽或返回。 |
| ConsoleUI::readSaveRetry(bool& retry) | 建档失败后写入是否重试。 |

读取成功时返回 true 并写入最后一个引用参数，输入结束时返回 false。ConsoleUI 从角色与战斗日志读取数据并渲染。

## 存档

| 接口 | 调用约定 |
| --- | --- |
| SaveManager(directory, stageCount) | 传入字符串形式的存档目录和关卡总数，由文件模块校验关卡范围。 |
| SaveManager::readSlot(int) | 查看指定槽位。返回空槽、可读、损坏或无法读取，只有可读时才使用其中的数据。 |
| SaveManager::readSlots() | 按编号返回固定长度数组，包含全部十个槽位的状态。 |
| SaveManager::createSlot(const SaveData&, int& slot) | 从 1 到 10 找最小空号。Saved 表示成功并写入槽号，Full 表示槽位已满，Failed 表示读写失败。 |
| SaveManager::updateSlot(int, const SaveData&) | 只更新可读的当前存档，成功返回 true。 |

槽号范围为 1 到 10。损坏或无法读取的文件仍占用对应槽位。`SaveData` 包含名字、职业和下一关编号。存档文件的第一个字段是格式版本，后面依次为名字、职业和下一关编号。

## 角色与技能

| 接口 | 调用约定 |
| --- | --- |
| Character::getHp()、getMaxHp()、getMp()、getMaxMp() | 只读查询生命和法力的当前值或上限，返回 int。 |
| Character::getAttack()、getDefense()、getShield()、getBurnRounds() | 只读查询攻击、防御、护盾和灼烧剩余次数，返回 int。 |
| Character::getName() | 只读查询名字，返回有效期随角色对象的 const std::string&。 |
| Character(std::string, const Stats&) | 创建满生命、满法力的角色。 |
| Character::calculatePhysicalDamage(int power) const | 由受击者扣除防御，返回至少 1 点物理伤害。 |
| Character::takeDamage(int, bool ignoreShield = false) | 返回实际扣除的生命。默认先扣护盾，灼烧可以绕过护盾。 |
| Character::heal(int)、spendMana(int) | 治疗返回实际恢复生命，扣法力成功返回 true。 |
| Character::gainShield(int)、clearShield() | 新护盾与现有护盾取较大值；有效行动开始时清除旧护盾。 |
| Character::applyBurn(int)、tickBurn() | 施加或刷新两次灼烧；结算返回实际扣除的生命。 |
| createPlayer(ProfessionChoice, const std::string&) | 由职业模块创建玩家，供职业预览、新建和读档共用。 |
| getProfessionPreview(ProfessionChoice) | 返回指定职业的名称、初始属性和玩法特点。 |
| Player 构造函数 | 接收名字、职业属性和两个 std::unique_ptr<Skill>，由玩家独占这两项技能。 |
| Player::getSkill(std::size_t) | 通过 0 或 1 读取玩家拥有的一项技能。 |
| Player::usePotion()、rest() | 尝试喝药并返回恢复量；关间休整回满状态和药水。 |
| Skill::getName()、getDescription()、getManaCost() | 只读查询名称、描述和法力消耗。 |
| Skill::apply(Character&, Character&, BattleLog&) | Battle 扣费后按顺序传入施法者、敌人和日志。apply() 对施法者施加护盾或治疗，对敌人造成伤害，并记录结果。 |
| Enemy::planAction(unsigned int) const | 按从 1 开始的回合编号，返回当前敌人意图。 |

## 战斗

Battle::run(int, const char*, Player&, Enemy&, const ConsoleUI&) 接收关卡编号、关卡名称、玩家和敌人，以引用使用对象。返回胜利、战败或撤退。输入结束时返回 BattleResult::InputEnded。

BattleLog::add(std::string) 保留最近六条记录。BattleLog::entries() 返回按产生顺序排列的只读 vector 引用。ConsoleUI::showBattleState 按原顺序显示日志，ConsoleUI::showBattleSummary 复制并反转记录，把最新行动显示在前。
