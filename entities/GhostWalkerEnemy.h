#pragma once
#ifndef GHOSTWALKERENEMY_H
#define GHOSTWALKERENEMY_H

#include "WalkerEnemy.h"

class GhostWalkerEnemy : public WalkerEnemy {
public:
    GhostWalkerEnemy(float posX, float posY, const sf::Texture &texture, int difficulty, const std::vector<std::vector<std::unique_ptr<Tile>>>& mapTiles);
    bool ignoresTerrain() const override;
    void finishEnemySetup() override;

protected:
};

#endif // GHOSTWALKEREMY_H
