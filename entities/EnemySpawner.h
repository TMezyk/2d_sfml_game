#pragma once
#ifndef ENEMYSPAWNER_H
#define ENEMYSPAWNER_H

#include <unordered_map>
#include <functional>
#include "Enemy.h"
#include "Tile.h"

class EnemySpawner {
public:
    EnemySpawner(const sf::Texture& texture, const int& difficulty, const std::vector<std::vector<std::unique_ptr<Tile>>>& tiles);
    std::vector<std::shared_ptr<Enemy>> spawnEnemies(const std::vector<std::vector<std::unique_ptr<Tile>>>& tiles);
    std::vector<std::shared_ptr<Enemy>> spawnFromPreset(const std::vector<std::pair<char,sf::Vector2i>>& enemyStates);
private:
    std::unordered_map<char, std::function<std::shared_ptr<Enemy>(float, float)>> enemyMap;
};



#endif //ENEMYSPAWNER_H
