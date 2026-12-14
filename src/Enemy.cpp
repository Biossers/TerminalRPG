#include "../include/Enemy.hpp"

Enemy::Enemy(const std::string& name, const Stats& stats, const Pattern& pattern)
    : Character(name, stats), pattern(pattern) {}

EnemyIntent Enemy::planAction(unsigned int round) const {
    return pattern[(round - 1) % pattern.size()];
}
