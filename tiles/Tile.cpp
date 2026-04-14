#include "Tile.h"

Tile::Tile(float posX, float posY, const sf::Texture& texture)
    : sprite(texture)
{
    sprite.setPosition({posX, posY});
}


Tile::~Tile() { }

sf::Vector2f Tile::getPosition() const {
    return sprite.getPosition();
}

void Tile::setPosition(float x, float y) {
    sprite.setPosition({x, y});
}

sf::FloatRect Tile::getBounds() const {
    return sprite.getGlobalBounds();
}