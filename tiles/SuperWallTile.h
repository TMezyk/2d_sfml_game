#pragma once
#ifndef SUPERWALLTILE_H
#define SUPERWALLTILE_H

#include "Tile.h"

class SuperWallTile : public Tile {
private:
    bool currentlyPassable;
    float currentPassSpeed;
    bool broken;
    bool currentlyBreakable;
    int breakStage;

public:
    SuperWallTile(float posX, float posY, const sf::Texture& texture);

    bool isPassable() const override;
    float getSpeed() const override;
    bool isActivable() const override;
    void activateTile() override;
    bool isActivated() const override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // SUPERWALLTILE_H