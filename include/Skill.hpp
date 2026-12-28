#pragma once

#include <string>

class Character;

class Skill {
public:
    virtual ~Skill() = default;  // 销毁技能对象。

    const std::string& getName() const;  // 返回技能名称。
    const std::string& getDescription() const;  // 返回技能说明。
    int getManaCost() const;  // 返回使用技能需要的法力。

    virtual std::string apply(Character& user, Character& enemy) const = 0;  // 战斗扣除法力后，执行技能并返回效果说明。

protected:
    Skill(const std::string& name, const std::string& description, int manaCost);  // 设置技能名称、说明和法力消耗。

private:
    std::string name;
    std::string description;
    int manaCost;
};

class HeavyStrike : public Skill {
public:
    HeavyStrike();  // 设置重击的说明和消耗。
    std::string apply(Character& user, Character& enemy) const override;  // 提高本次攻击的威力，造成物理伤害。
};

class IronWall : public Skill {
public:
    IronWall();  // 设置铁壁的说明和消耗。
    std::string apply(Character& user, Character& enemy) const override;  // 给自己加上临时护盾。
};

class Fireball : public Skill {
public:
    Fireball();  // 设置火球术的说明和消耗。
    std::string apply(Character& user, Character& enemy) const override;  // 造成魔法伤害，敌人存活时附加灼烧。
};

class ArcaneBlast : public Skill {
public:
    ArcaneBlast();  // 设置奥术冲击的说明和消耗。
    std::string apply(Character& user, Character& enemy) const override;  // 对敌人造成 30 点魔法伤害。
};

class Heal : public Skill {
public:
    Heal();  // 设置治疗术的说明和消耗。
    std::string apply(Character& user, Character& enemy) const override;  // 为自己恢复生命并返回实际恢复量的说明。
};

class Smite : public Skill {
public:
    Smite();  // 设置惩戒的说明和消耗。
    std::string apply(Character& user, Character& enemy) const override;  // 对敌人造成 25 点魔法伤害。
};
