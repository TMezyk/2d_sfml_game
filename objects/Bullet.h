#pragma once
#ifndef BULLET_H
#define BULLET_H

#include <SFML/Graphics.hpp>

class Bullet : public sf::Drawable {
private:
    int damage;

public:
    Bullet(const sf::Vector2f& position, const sf::Vector2f& velocity, const sf::Texture& texture, int dmg);

    void update(float deltaTime);
    bool isOffScreen(const sf::RenderWindow& window) const;
    sf::FloatRect getBounds() const;
    bool toDelete = false;
    int getDamage() const;

protected:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

    sf::Sprite sprite;
    sf::Vector2f bulletSpeed;
};

#endif // BULLET_H