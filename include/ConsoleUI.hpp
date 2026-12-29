#pragma once

#include <string>
#include <vector>

class Character;
class Enemy;
class Player;
struct SaveData;
struct SaveSlot;
enum class BattleAction;
enum class EnemyIntent;
enum class ProfessionChoice;

class ConsoleUI {
public:
    int mainMenu() const;  // 显示主菜单并读取选择。
    void showInstructions() const;  // 显示游戏操作说明。

    int professionMenu() const;  // 列出职业并读取选择。
    int confirmProfession(const Player& preview) const;  // 展示职业属性和技能，询问是否选用。
    std::string readCharacterName() const;  // 读取角色名，保留名字中的空格。
    void showCharacterSummary(const std::string& name, ProfessionChoice profession) const;  // 显示角色名和职业。
    
    BattleAction battleMenu(const Player& player) const;  // 显示战斗菜单并读取玩家行动。
    void showBattleState(int stageNumber, const std::string& stageName, unsigned int round,
                        const Player& player, const Enemy& enemy, EnemyIntent intent,
                        const std::vector<std::string>& messages) const;  // 显示关卡、回合、双方状态和敌人意图。
    void showBattleSummary(const std::vector<std::string>& messages) const;  // 从最新一条开始显示战斗记录。
    void showCharacterDetails(const Character& character) const;  // 显示角色的攻防属性和当前状态。

    int stageMenu() const;  // 询问继续闯关、保存还是返回主菜单。
    void showSaveSlots(const std::vector<SaveSlot>& slots) const;  // 列出所有存档槽位及其状态。
    int readSaveSlot() const;  // 读取槽号，选 0 返回。
    int confirmSaveSlot(int slot) const;  // 确认目标槽位，选 0 重选。
    int confirmOverwrite(int slot, const SaveData& data) const;  // 显示原存档并询问是否覆盖。
    int saveRetryMenu() const;  // 保存失败时询问是否重试。
    void showMessage(const std::string& message) const;  // 显示一条提示。

private:
    void showSaveSlot(int slot, const SaveData& data) const;  // 显示指定槽位的角色和进度。
    int readChoice(const std::string& prompt, int maxChoice) const;  // 读取范围内的选项，输入结束返回 -1。
    std::string healthBar(const Player& player) const;  // 根据玩家剩余生命生成血条。
    std::string statusText(const Character& character) const;  // 返回正常状态或灼烧剩余次数。
    std::string describeIntent(EnemyIntent intent) const;  // 用文字说明敌人准备做什么。
    void printBattleEntries(const std::vector<std::string>& entries, const std::string& title) const;  // 打印标题和各条战斗记录。
};
