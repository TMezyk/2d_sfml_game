#include "PlayerStartTile.h"

PlayerStartTile::PlayerStartTile(float posX, float posY, const sf::Texture& texture)
    : Tile(posX, posY, texture)
{
    sprite.setTextureRect(sf::IntRect({180, 0}, {60, 60}));
}

bool PlayerStartTile::isPassable() const {
    return true;
}
float PlayerStartTile::getSpeed() const {
    return 10.f;
}

void PlayerStartTile::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}