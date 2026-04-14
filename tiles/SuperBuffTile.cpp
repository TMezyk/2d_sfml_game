#include "SuperBuffTile.h"

SuperBuffTile::SuperBuffTile(float posX, float posY, const sf::Texture& texture)
    : Tile(posX, posY, texture), broken(false)
{
    sprite.setTextureRect(sf::IntRect({600, 0}, {60, 60}));
    specialType=4;
}

bool SuperBuffTile::isPassable() const {
    return true;
}
float SuperBuffTile::getSpeed() const {
    return 10.f;
}
void SuperBuffTile::activateTile() {
    broken = true;
    sprite.setTextureRect(sf::IntRect({660, 0}, {60, 60}));
}

bool SuperBuffTile::isActivated() const {
    return broken;
}

bool SuperBuffTile::isActivable() const {
    return true;
}


void SuperBuffTile::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}