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

    const SkillInfo& getInfo() const;

    // 法力由 Battle 统一扣除。
    virtual void apply(Character& user, Character& target, BattleLog& log) const = 0;

private:
    SkillKind kind;
};

const SkillInfo& getSkillInfo(SkillKind kind);
std::unique_ptr<Skill> makeSkill(SkillKind kind);

int physicalDamage(int power, const Character& target);
void dealDamage(const Character& user, Character& target, int damage,
                const char* action, BattleLog& log);
