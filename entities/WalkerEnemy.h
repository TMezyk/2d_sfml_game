#pragma once
#ifndef WALKERENEMY_H
#define WALKERENEMY_H

#include "Enemy.h"
#include "Tile.h"

class WalkerEnemy : public Enemy {
private:
    const std::vector<std::vector<std::unique_ptr<Tile>>>& tiles;
    sf::Vector2f movement;
    bool moving;
    sf::Vector2f moveTarget;
    float moveCooldown;
    float timeSinceLastMove;


public:
    WalkerEnemy(float posX, float posY, const sf::Texture& texture, const int& difficulty, const std::vector<std::vector<std::unique_ptr<Tile>>>& mapTiles);
    void update(float deltaTime) override;
    void takeDamage(int dmg) override;
    bool ignoresTerrain() const override;
    bool isMoving() const;
    void finishEnemySetup() override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};



#endif //WALKERENEMY_H
