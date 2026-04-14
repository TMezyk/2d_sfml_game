#include "TreeTile.h"

TreeTile::TreeTile(float posX, float posY, const sf::Texture& texture)
    : Tile(posX, posY, texture)
{
    sprite.setTextureRect(sf::IntRect({720, 0}, {60, 60}));
}

bool TreeTile::isPassable() const {
    return true;
}
float TreeTile::getSpeed() const {
    return 4.25f;
}

void TreeTile::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}