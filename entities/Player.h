#pragma once
#include <SFML/Graphics.hpp>
#include "Tile.h"

class Player : public sf::Drawable {
private:
    const std::vector<std::vector<std::unique_ptr<Tile>>>& tiles;
    sf::Vector2f movement;
    bool moving;
    sf::Vector2f moveTarget;
    float moveCooldown;
    float timeSinceLastMove;
    bool strider;

public:
    Player(const sf::Texture& texture, float startX, float startY, const std::vector<std::vector<std::unique_ptr<Tile>>>& mapTiles);
    void update(float deltaTime);
    sf::Vector2f getPosition() const;
    void setPosition(float x, float y);
    bool collides(const sf::FloatRect& other) const;
    sf::Vector2f getVelocity() const;
    bool isMoving() const;
    bool getMovePrereq() const;
    sf::FloatRect getBounds() const;
    void setHasStrider(bool has);

protected:
    virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;
    sf::Sprite sprite;

};