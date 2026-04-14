#include "EliteWalkerEnemy.h"

EliteWalkerEnemy::EliteWalkerEnemy(float posX, float posY, const sf::Texture &texture, int difficulty, const std::vector<std::vector<std::unique_ptr<Tile>>>& mapTiles)
    : WalkerEnemy(posX, posY, texture, difficulty+20, mapTiles)
{ }

void EliteWalkerEnemy::finishEnemySetup() {
    type=67;
    textureBeginPointY=480;
    sprite.setTextureRect({sf::IntRect({0, textureBeginPointY}, {60, 60})});
    sprite.setOrigin({30.f, 30.f});
}

