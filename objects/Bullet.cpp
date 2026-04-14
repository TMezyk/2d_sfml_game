#include "Bullet.h"

Bullet::Bullet(const sf::Vector2f& position, const sf::Vector2f& velocity, const sf::Texture& texture, int dmg)
: sprite(texture), damage(dmg)
{
    if (velocity==sf::Vector2f(0,0))
        bulletSpeed={0,1};
    else
        bulletSpeed=velocity;
    sprite.setOrigin({4.f, 4.f});
    sprite.setPosition(position);
    sprite.setTextureRect(sf::IntRect({0,0},{8,8}));
}

void Bullet::update(float deltaTime) {
    sprite.move(bulletSpeed * 500.f * deltaTime);
}

bool Bullet::isOffScreen(const sf::RenderWindow& window) const {
    return !window.getViewport(window.getView()).contains({static_cast<int>(sprite.getPosition().x),static_cast<int>(sprite.getPosition().y)});
}

sf::FloatRect Bullet::getBounds() const {
    return sprite.getGlobalBounds();
}

int Bullet::getDamage() const {
    return damage;
}

void Bullet::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}