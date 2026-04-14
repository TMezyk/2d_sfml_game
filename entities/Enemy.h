#pragma once
#ifndef ENEMY_H
#define ENEMY_H
#include "SFML/Graphics.hpp"

class Enemy : public sf::Drawable {
private:
    sf::Texture texture;

public:
    Enemy(float posX, float posY, const sf::Texture& texture, int hp, int dmg);
    virtual ~Enemy() = default;
    virtual void update(float deltaTime) = 0;
    virtual void takeDamage(int dmg) = 0;
    virtual bool ignoresTerrain() const { return false; }
    bool isDead() const;
    int getDamage() const;
    int getHealth() const;
    sf::FloatRect getBounds() const;
    sf::Vector2f getPosition() const;
    virtual void finishEnemySetup() = 0;
    int getType() const;

protected:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const = 0;
    sf::Sprite sprite;
    int health;
    int damage;
    int textureBeginPointY;
    char type;
};

#endif //ENEMY_H
