#include "GrassTile.h"

GrassTile::GrassTile(float posX, float posY, const sf::Texture& texture)
    : Tile(posX, posY, texture)
{
    sprite.setTextureRect(sf::IntRect({0, 0}, {60, 60}));
}

bool GrassTile::isPassable() const {
    return true;
}
float GrassTile::getSpeed() const {
    return 10.f;
}

void GrassTile::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}