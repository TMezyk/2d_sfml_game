#include "WaterTile.h"

WaterTile::WaterTile(float posX, float posY, const sf::Texture& texture)
    : Tile(posX, posY, texture)
{
    sprite.setTextureRect(sf::IntRect({60, 0}, {60, 60}));
}

bool WaterTile::isPassable() const {
    return true;
}
float WaterTile::getSpeed() const {
    return 6.5f;
}

void WaterTile::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}