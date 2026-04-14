#pragma once
#ifndef FINISHTILE_H
#define FINISHTILE_H

#include "Tile.h"

class FinishTile : public Tile {
public:
    FinishTile(float posX, float posY, const sf::Texture& texture);

    bool isPassable() const override;
    float getSpeed() const override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // FINISHTILE_H