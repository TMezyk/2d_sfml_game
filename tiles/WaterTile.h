#pragma once
#ifndef WATERTILE_H
#define WATERTILE_H

#include "Tile.h"

class WaterTile : public Tile {
public:
    WaterTile(float posX, float posY, const sf::Texture& texture);

    bool isPassable() const override;
    float getSpeed() const override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // WATERTILE_H