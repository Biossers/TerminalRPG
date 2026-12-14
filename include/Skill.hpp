#pragma once

#include <string>

class BattleLog;
class Character;

class Skill {
public:
    virtual ~Skill() = default;

    const std::string& getName() const;
    const std::string& getDescription() const;
    int getManaCost() const;

    // Battle 扣除法力并传入双方，具体技能决定对谁生效。
    virtual void apply(Character& user, Character& enemy, BattleLog& log) const = 0;

protected:
    Skill(const std::string& name, const std::string& description, int manaCost);

private:
    std::string name;
    std::string description;
    int manaCost;
};

class HeavyStrike final : public Skill {
public:
    HeavyStrike();
    void apply(Character& user, Character& enemy, BattleLog& log) const override;
};

class IronWall final : public Skill {
public:
    IronWall();
    void apply(Character& user, Character& enemy, BattleLog& log) const override;
};

class Fireball final : public Skill {
public:
    Fireball();
    void apply(Character& user, Character& enemy, BattleLog& log) const override;
};

class ArcaneBlast final : public Skill {
public:
    ArcaneBlast();
    void apply(Character& user, Character& enemy, BattleLog& log) const override;
};

class Heal final : public Skill {
public:
    Heal();
    void apply(Character& user, Character& enemy, BattleLog& log) const override;
};

class Smite final : public Skill {
public:
    Smite();
    void apply(Character& user, Character& enemy, BattleLog& log) const override;
};
