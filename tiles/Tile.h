#pragma once
#ifndef TILE_H
#define TILE_H

#include <SFML/Graphics.hpp>

class Tile : public sf::Drawable {

public:
    Tile(float posX, float posY, const sf::Texture& texture);
    virtual ~Tile();
    sf::Vector2f getPosition() const;
    void setPosition(float posX, float posY);
    sf::FloatRect getBounds() const;
    virtual bool isPassable() const = 0;
    virtual float getSpeed() const = 0;
    virtual bool isActivable() const { return false; }
    virtual bool isActivated() const { return false; }
    virtual void activateTile() {}
    char specialType = 0;

protected:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const = 0;
    sf::Sprite sprite;
};

#endif
