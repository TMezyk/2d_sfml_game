#pragma once
#ifndef PLAYERSTARTTILE_H
#define PLAYERSTARTTILE_H

#include "Tile.h"

class PlayerStartTile : public Tile {
public:
    PlayerStartTile(float posX, float posY, const sf::Texture& texture);

    bool isPassable() const override;
    float getSpeed() const override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // PLAYERSTARTTILE_H