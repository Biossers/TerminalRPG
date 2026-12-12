#pragma once

#include <memory>

class BattleLog;
class Character;

enum class TargetType {
    Self,
    Enemy
};

enum class SkillKind {
    HeavyStrike,
    IronWall,
    Fireball,
    ArcaneBlast,
    Heal,
    Smite
};

struct SkillInfo {
    const char* name;
    const char* description;
    int manaCost;
    TargetType target;
};

class Skill {
public:
    explicit Skill(SkillKind kind);
    virtual ~Skill() = default;

    // 取技能名、法力消耗和目标，菜单与战斗都能用。
    const SkillInfo& getInfo() const;

    // 把技能效果加到目标身上并记日志。法力由战斗模块先扣。
    virtual void apply(Character& user, Character& target, BattleLog& log) const = 0;

private:
    SkillKind kind;
};

// 菜单查技能资料时可以直接用编号，创建角色时再做出技能对象。
const SkillInfo& getSkillInfo(SkillKind kind);
std::unique_ptr<Skill> makeSkill(SkillKind kind);

// 按目标防御算物理伤害，至少为 1。
int physicalDamage(int power, const Character& target);
// 让目标承受算好的伤害，再把实际结果记进日志。
void dealDamage(const Character& user, Character& target, int damage,
                const char* action, BattleLog& log);
