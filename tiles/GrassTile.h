#pragma once
#ifndef GRASSTILE_H
#define GRASSTILE_H

#include "Tile.h"

class GrassTile : public Tile {
public:
    GrassTile(float posX, float posY, const sf::Texture& texture);

    bool isPassable() const override;
    float getSpeed() const override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // GRASSTILE_H