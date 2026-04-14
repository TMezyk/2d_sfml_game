#pragma once
#ifndef ENEMYTILE_H
#define ENEMYTILE_H

#include "Tile.h"

class EnemyTile : public Tile {
private:
    bool broken;

public:
    EnemyTile(float posX, float posY, const sf::Texture& texture);

    bool isPassable() const override;
    float getSpeed() const override;
    void activateTile() override;
    bool isActivated() const override;

protected:
    void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
};

#endif // ENEMYTILE_H