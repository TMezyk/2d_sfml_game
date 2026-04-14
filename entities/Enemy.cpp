#include "Enemy.h"

Enemy::Enemy(float posX, float posY, const sf::Texture& texture, int hp, int dmg)
    : sprite(texture), health(hp), damage(dmg)
{
    sprite.setPosition({posX,posY});
}

sf::FloatRect Enemy::getBounds() const {
    return sprite.getGlobalBounds();
}

int Enemy::getType() const {
    return type;
}


int Enemy::getDamage() const {
    return damage;
}

int Enemy::getHealth() const {
    return health;
}

bool Enemy::isDead() const {
    return health<=0;
}

sf::Vector2f Enemy::getPosition() const {
    return sprite.getPosition();
}


