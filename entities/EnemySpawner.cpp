#include "EnemySpawner.h"

#include "Enemy.h"
#include "WalkerEnemy.h"
#include "GhostWalkerEnemy.h"
#include "EliteWalkerEnemy.h"
#include "EliteGhostWalkerEnemy.h"

EnemySpawner::EnemySpawner(const sf::Texture& texture, const int& difficulty, const std::vector<std::vector<std::unique_ptr<Tile>>>& tiles) {
    enemyMap[65] = [&texture, &difficulty, &tiles](float x, float y) {
        return std::make_shared<WalkerEnemy>(WalkerEnemy(x, y, texture, difficulty, tiles));
    };

    enemyMap[66] = [&texture, &difficulty, &tiles](float x, float y) {
        return std::make_shared<GhostWalkerEnemy>(GhostWalkerEnemy(x, y, texture, difficulty, tiles));
    };

    enemyMap[67] = [&texture, &difficulty, &tiles](float x, float y) {
        return std::make_shared<EliteWalkerEnemy>(EliteWalkerEnemy(x, y, texture, difficulty, tiles));
    };

    enemyMap[68] = [&texture, &difficulty, &tiles](float x, float y) {
        return std::make_shared<EliteGhostWalkerEnemy>(EliteGhostWalkerEnemy(x, y, texture, difficulty, tiles));
    };
}

    std::vector<std::shared_ptr<Enemy>> EnemySpawner::spawnEnemies(const std::vector<std::vector<std::unique_ptr<Tile>>>& tiles) {
        std::vector<std::shared_ptr<Enemy>> enemies;

        for (auto& tileRow : tiles) {
            for (auto& tile : tileRow) {
                if (tile->specialType==3) {
                    int foundEnemy=(std::rand()%2+65);
                    if (foundEnemy<67 && std::rand()%5==0) foundEnemy+=2;
                    auto it = enemyMap.find(foundEnemy);
                    if (it != enemyMap.end()) {
                        auto foe = it->second(tile->getPosition().x+30,tile->getPosition().y+30);
                        foe->finishEnemySetup();
                        enemies.push_back(foe);
                    }
                    else {
                        auto foe = enemyMap.at(0)(tile->getPosition().x+30,tile->getPosition().y+30);
                        foe->finishEnemySetup();
                        enemies.push_back(foe);
                    }
                }
        }
    }
    return enemies;
}

std::vector<std::shared_ptr<Enemy>> EnemySpawner::spawnFromPreset(const std::vector<std::pair<char,sf::Vector2i>>& enemyData) {
    std::vector<std::shared_ptr<Enemy>> enemies;

    for (auto enemy : enemyData){
            auto it = enemyMap.find(enemy.first);
            if (it != enemyMap.end()) {
                auto foe = it->second(60 * enemy.second.x + 30, 60 * enemy.second.y + 30);
                foe->finishEnemySetup();
                enemies.push_back(foe);
            }
            else {
                auto foe = enemyMap.at(0)(60 * enemy.second.x +30, 60 * enemy.second.y +30);
                foe->finishEnemySetup();
                enemies.push_back(foe);
            }
    }
    return enemies;
}