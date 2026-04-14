#include "FinishTile.h"

FinishTile::FinishTile(float posX, float posY, const sf::Texture& texture)
    : Tile(posX, posY, texture)
{
    sprite.setTextureRect(sf::IntRect({240, 0}, {60, 60}));
    specialType=1;
}

bool FinishTile::isPassable() const {
    return true;
}
float FinishTile::getSpeed() const {
    return 10.f;
}

void FinishTile::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}