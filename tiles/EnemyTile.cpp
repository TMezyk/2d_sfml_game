#include "EnemyTile.h"

EnemyTile::EnemyTile(float posX, float posY, const sf::Texture& texture)
    : Tile(posX, posY, texture), broken(false)
{
    sprite.setTextureRect(sf::IntRect({480, 0}, {60, 60}));
    specialType=3;
}

bool EnemyTile::isPassable() const {
    return true;
}
float EnemyTile::getSpeed() const {
    return 10.f;
}
void EnemyTile::activateTile() {
    broken = true;
    sprite.setTextureRect(sf::IntRect({540, 0}, {60, 60}));
}

bool EnemyTile::isActivated() const {
    return broken;
}

void EnemyTile::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}