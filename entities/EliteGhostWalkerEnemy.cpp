#include "EliteGhostWalkerEnemy.h"

EliteGhostWalkerEnemy::EliteGhostWalkerEnemy(float posX, float posY, const sf::Texture &texture, int difficulty, const std::vector<std::vector<std::unique_ptr<Tile>>>& mapTiles)
    : GhostWalkerEnemy(posX, posY, texture, difficulty+20, mapTiles)
{ }

void EliteGhostWalkerEnemy::finishEnemySetup() {
    type=68;
    textureBeginPointY=720;
    sprite.setTextureRect({sf::IntRect({0, textureBeginPointY}, {60, 60})});
    sprite.setOrigin({30.f, 30.f});
}

