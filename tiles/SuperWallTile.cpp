#include "SuperWallTile.h"

SuperWallTile::SuperWallTile(float posX, float posY, const sf::Texture& texture)
    : Tile(posX, posY, texture), currentlyPassable(false), currentPassSpeed(0.f), broken(false), currentlyBreakable(true), breakStage(1)
{
    sprite.setTextureRect(sf::IntRect({780, 0}, {60, 60}));
}

bool SuperWallTile::isPassable() const {
    return currentlyPassable;
}
float SuperWallTile::getSpeed() const {
    return currentPassSpeed;
}
bool SuperWallTile::isActivable() const {
    return currentlyBreakable;
}
bool SuperWallTile::isActivated() const {
    return broken;
}
void SuperWallTile::activateTile() {
    if (breakStage < 3) breakStage++;
    else {
        currentlyPassable = true;
        currentPassSpeed = 2.f;
        broken = true;
        currentlyBreakable = false;
        sprite.setTextureRect(sf::IntRect({840, 0}, {60, 60}));
    }
}

void SuperWallTile::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}