#pragma once
#ifndef WALLTILE_H
#define WALLTILE_H

#include "Tile.h"

class WallTile : public Tile {
private:
    bool currentlyPassable;
    float currentPassSpeed;
    bool broken;
    bool currentlyBreakable;

public:
    WallTile(float posX, float posY, const sf::Texture& texture);

    bool isPassable() const override;
    float getSpeed() const override;
    bool isActivable() const override;
    void activateTile() override;
    bool isActivated() const override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // WALLTILE_H