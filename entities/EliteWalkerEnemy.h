#pragma once
#ifndef ELITEWALKERENEMY_H
#define ELITEWALKERENEMY_H

#include "WalkerEnemy.h"

class EliteWalkerEnemy : public WalkerEnemy {
public:
    EliteWalkerEnemy(float posX, float posY, const sf::Texture &texture, int difficulty, const std::vector<std::vector<std::unique_ptr<Tile>>>& mapTiles);
    void finishEnemySetup() override;

protected:
};

#endif // ELITEWALKEREMY_H
