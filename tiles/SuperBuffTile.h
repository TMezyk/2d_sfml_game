#pragma once
#ifndef SUPERBUFFTILE_H
#define SUPERBUFFTILE_H

#include "Tile.h"

class SuperBuffTile : public Tile {
private:
    bool broken;

public:
    SuperBuffTile(float posX, float posY, const sf::Texture& texture);

    bool isPassable() const override;
    float getSpeed() const override;
    void activateTile() override;
    bool isActivated() const override;
    bool isActivable() const override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // SUPERBUFFTILE_H