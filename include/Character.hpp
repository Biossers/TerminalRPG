#pragma once

#include <string>

struct Stats {
    int maxHp = 0;
    int maxMp = 0;
    int attack = 0;
    int defense = 0;
};

class Character {
public:
    Character(const std::string& name, const Stats& baseStats);  // 用名字和基础属性创建角色。
    virtual ~Character() = default;  // 销毁角色时一并清理对应的玩家或敌人数据。

    const std::string& getName() const;  // 返回角色名。
    int getMaxHp() const;  // 返回生命上限。
    int getHp() const;  // 返回当前生命。
    int getMaxMp() const;  // 返回法力上限。
    int getMp() const;  // 返回当前法力。
    int getAttack() const;  // 返回攻击力。
    int getDefense() const;  // 返回防御力。
    int getShield() const;  // 返回剩余护盾值。
    int getBurnRounds() const;  // 返回灼烧还会生效几次。

    int calculatePhysicalDamage(int power) const;  // 扣除防御后计算物理伤害，最低为 1 点。

    int takeDamage(int damage, bool ignoreShield = false);  // 默认先扣护盾，返回实际损失的生命。

    int heal(int amount);  // 恢复生命并返回实际恢复量。
    bool spendMana(int amount);  // 尝试扣除法力，不够时返回 false。
    bool isAlive() const;  // 判断角色是否还活着。

    void gainShield(int amount);  // 新旧护盾只保留较大的一个。
    void clearShield();  // 清除剩余护盾。

    void applyBurn(int damage);  // 施加灼烧，再次施加时重置为两次。
    int tickBurn();  // 结算一次灼烧，绕过护盾并返回掉血量。

protected:
    void recover();  // 回满生命和法力，清除护盾和灼烧。

private:
    std::string name;
    Stats stats;  // 基础属性与战斗中变化的数值分开保存。
    int hp;
    int mp;
    int shield = 0;
    int burnRounds = 0;
    int burnDamage = 0;
};

std::string dealDamage(const Character& user, Character& target, int damage,
                       const std::string& action);  // 扣除目标的护盾和生命，返回伤害说明。
