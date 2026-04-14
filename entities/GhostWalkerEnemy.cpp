#include "GhostWalkerEnemy.h"

GhostWalkerEnemy::GhostWalkerEnemy(float posX, float posY, const sf::Texture &texture, int difficulty, const std::vector<std::vector<std::unique_ptr<Tile>>>& mapTiles)
    : WalkerEnemy(posX, posY, texture, difficulty, mapTiles)
{ }

bool GhostWalkerEnemy::ignoresTerrain() const {
    return true;
}

void GhostWalkerEnemy::finishEnemySetup() {
    type=66;
    textureBeginPointY=240;
    sprite.setTextureRect({sf::IntRect({0, textureBeginPointY}, {60, 60})});
    sprite.setOrigin({30.f, 30.f});
}

