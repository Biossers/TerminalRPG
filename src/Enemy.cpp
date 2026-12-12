#include "../include/Enemy.hpp"

#include <utility>

Enemy::Enemy(std::string name, const Stats& stats, const Pattern& pattern)
    : Character(std::move(name), stats), pattern(pattern) {}

EnemyIntent Enemy::planAction(unsigned int round) const {
    return pattern[(round - 1) % pattern.size()];
}
