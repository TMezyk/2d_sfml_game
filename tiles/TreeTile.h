#pragma once
#ifndef TREERTILE_H
#define TREETILE_H

#include "Tile.h"

class TreeTile : public Tile {
public:
    TreeTile(float posX, float posY, const sf::Texture& texture);

    bool isPassable() const override;
    float getSpeed() const override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // TREETILE_H