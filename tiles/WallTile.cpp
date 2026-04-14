#include "WallTile.h"

WallTile::WallTile(float posX, float posY, const sf::Texture& texture)
    : Tile(posX, posY, texture), currentlyPassable(false), currentPassSpeed(0.f), broken(false), currentlyBreakable(true)
{
    sprite.setTextureRect(sf::IntRect({120, 0}, {60, 60}));
}

bool WallTile::isPassable() const {
    return currentlyPassable;
}
float WallTile::getSpeed() const {
    return currentPassSpeed;
}
bool WallTile::isActivable() const {
    return currentlyBreakable;
}
bool WallTile::isActivated() const {
    return broken;
}
void WallTile::activateTile() {
   currentlyPassable = true;
   currentPassSpeed = 2.f;
   broken = true;
   currentlyBreakable = false;
   sprite.setTextureRect(sf::IntRect({300, 0}, {60, 60}));
}

void WallTile::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}