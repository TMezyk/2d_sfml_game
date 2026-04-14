#include "WalkerEnemy.h"
#include <cmath>

WalkerEnemy::WalkerEnemy(float posX, float posY, const sf::Texture &texture, const int& difficulty, const std::vector<std::vector<std::unique_ptr<Tile>>>& mapTiles)
    : Enemy(posX, posY, texture, 3+(3*(difficulty/10)),1+(difficulty/10)), tiles(mapTiles), moving(false), movement({0.f, 0.f}),
moveCooldown((0.6f + static_cast<float>(rand()) / RAND_MAX * 0.2f)*(1.f / (1.f + 0.5f * std::log2(1.f + difficulty / 10.f)))), timeSinceLastMove(0.f)
{ }

void WalkerEnemy::update(float deltaTime) {

    if (!isDead()) {
        int gridX = static_cast<int>(sprite.getPosition().x / 60);
        int gridY = static_cast<int>(sprite.getPosition().y / 60);

        float distance = std::hypot(
        moveTarget.x - sprite.getPosition().x,
        moveTarget.y - sprite.getPosition().y
        );

        timeSinceLastMove += deltaTime;

        auto move = [this](float tp1, float tp2, float mv1, float mv2, int rpy) {
            moveTarget = {tp1+30, tp2+30};
            movement = {mv1, mv2};
            moving=true;
            sprite.setTextureRect(sf::IntRect({60,rpy},{60,60}));
        };

        char direction = -1;
        if (!moving) direction = std::rand()%4;
        if (direction==0&&timeSinceLastMove>=moveCooldown)
            if (gridY>0&&!moving&&(tiles[gridY-1][gridX]->isPassable()||ignoresTerrain())) {
                sf::Vector2f tilePos = tiles[gridY-1][gridX]->getPosition();
                move(tilePos.x, tilePos.y, 0.f, -1.f, textureBeginPointY+180);
            }
        if (direction==1&&timeSinceLastMove>=moveCooldown)
            if (gridY<8&&!moving&&(tiles[gridY+1][gridX]->isPassable()||ignoresTerrain())) {
                sf::Vector2f tilePos = tiles[gridY+1][gridX]->getPosition();
                move(tilePos.x, tilePos.y, 0.f, 1.f, textureBeginPointY);
            }
        if (direction==2&&timeSinceLastMove>=moveCooldown)
            if (gridX>0&&!moving&&(tiles[gridY][gridX-1]->isPassable()||ignoresTerrain())) {
                sf::Vector2f tilePos = tiles[gridY][gridX-1]->getPosition();
                move(tilePos.x, tilePos.y, -1.f, 0.f, textureBeginPointY+120);
            }
        if (direction==3&&timeSinceLastMove>=moveCooldown)
            if (gridX<15&&!moving&&(tiles[gridY][gridX+1]->isPassable()||ignoresTerrain())) {
                sf::Vector2f tilePos = tiles[gridY][gridX+1]->getPosition();
                move(tilePos.x, tilePos.y, 1.f, 0.f, textureBeginPointY+60);
            }

        if (distance > 0.5f && moving) {
            sf::Vector2f direction = moveTarget - sprite.getPosition();
            sprite.move( direction * ((ignoresTerrain)()?7.5f:tiles[gridY][gridX]->getSpeed()) * deltaTime );
        }
        else if (moving) {
            moveTarget = {0.f, 0.f};
            timeSinceLastMove = 0.f;
            sprite.setTextureRect(sf::IntRect({0,sprite.getTextureRect().position.y},{60,60}));
            moving=false;
        }

    }
}

void WalkerEnemy::takeDamage(int dmg) {
    if (dmg>=health) health=0;
    else health -= dmg;
    if (isDead()) sprite.setTextureRect(sf::IntRect({120,sprite.getTextureRect().position.y},{60,60}));
}

bool WalkerEnemy::ignoresTerrain() const {return false;}

bool WalkerEnemy::isMoving() const {
    return moving;
}

void WalkerEnemy::finishEnemySetup() {
    type=65;
    textureBeginPointY=0;
    sprite.setTextureRect({sf::IntRect({0, textureBeginPointY}, {60, 60})});
    sprite.setOrigin({30.f, 30.f});
}

void WalkerEnemy::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}