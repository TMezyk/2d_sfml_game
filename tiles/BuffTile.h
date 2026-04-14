#pragma once
#ifndef BUFFTILE_H
#define BUFFTILE_H

#include "Tile.h"

class BuffTile : public Tile {
private:
    bool broken;

public:
    BuffTile(float posX, float posY, const sf::Texture& texture);

    bool isPassable() const override;
    float getSpeed() const override;
    void activateTile() override;
    bool isActivated() const override;
    bool isActivable() const override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // BUFFTILE_H