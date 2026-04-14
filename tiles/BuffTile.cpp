#include "BuffTile.h"

BuffTile::BuffTile(float posX, float posY, const sf::Texture& texture)
    : Tile(posX, posY, texture), broken(false)
{
    sprite.setTextureRect(sf::IntRect({360, 0}, {60, 60}));
    specialType=2;
}

bool BuffTile::isPassable() const {
    return true;
}
float BuffTile::getSpeed() const {
    return 10.f;
}
void BuffTile::activateTile() {
    broken = true;
    sprite.setTextureRect(sf::IntRect({420, 0}, {60, 60}));
}

bool BuffTile::isActivated() const {
    return broken;
}

bool BuffTile::isActivable() const {
    return true;
}


void BuffTile::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}