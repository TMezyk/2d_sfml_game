#pragma once
#ifndef ELITEGHOSTWALKERENEMY_H
#define ELTEGHOSTWALKERENEMY_H

#include "GhostWalkerEnemy.h"

class EliteGhostWalkerEnemy : public GhostWalkerEnemy {
public:
    EliteGhostWalkerEnemy(float posX, float posY, const sf::Texture &texture, int difficulty, const std::vector<std::vector<std::unique_ptr<Tile>>>& mapTiles);
    void finishEnemySetup() override;

protected:
};

#endif // ELITEGHOSTWALKEREMY_H
