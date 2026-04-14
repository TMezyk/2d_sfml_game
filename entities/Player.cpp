#include "Player.h"
#include <iostream>
#include <cmath>

Player::Player(const sf::Texture& texture, float startX, float startY, const std::vector<std::vector<std::unique_ptr<Tile>>>& mapTiles)
    : sprite(texture), tiles(mapTiles), moving(false), movement({0.f, 0.f}), moveCooldown(0.25f), timeSinceLastMove(0.f), strider(false) {
    sprite.setTextureRect({sf::IntRect({0, 0}, {60, 60})});
    sprite.setOrigin({30.f, 30.f});
    sprite.setPosition({startX, startY});
}

void Player::update(float deltaTime) {

    int gridX = static_cast<int>(sprite.getPosition().x / 60);
    int gridY = static_cast<int>(sprite.getPosition().y / 60);

    float distance = std::hypot(
    moveTarget.x - sprite.getPosition().x,
    moveTarget.y - sprite.getPosition().y
    );

    timeSinceLastMove += deltaTime;

    auto move = [this](float tp1, float tp2, float mv1, float mv2, int rpy) {
        moveTarget = {tp1+30, tp2+30};
        movement = {mv1, mv2};
        moving=true;
        sprite.setTextureRect(sf::IntRect({60,rpy},{60,60}));
    };

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::W)&&getMovePrereq())
        if (gridY>0&&!moving&&tiles[gridY-1][gridX]->isPassable()) {
            sf::Vector2f tilePos = tiles[gridY-1][gridX]->getPosition();
            move(tilePos.x, tilePos.y, 0.f, -1.f, 180);
        }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::S)&&getMovePrereq())
        if (gridY<8&&!moving&&tiles[gridY+1][gridX]->isPassable()) {
            sf::Vector2f tilePos = tiles[gridY+1][gridX]->getPosition();
            move(tilePos.x, tilePos.y, 0.f, 1.f, 0);
        }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::A)&&getMovePrereq())
        if (gridX>0&&!moving&&tiles[gridY][gridX-1]->isPassable()) {
            sf::Vector2f tilePos = tiles[gridY][gridX-1]->getPosition();
            move(tilePos.x, tilePos.y, -1.f, 0.f, 120);
        }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::D)&&getMovePrereq())
        if (gridX<15&&!moving&&tiles[gridY][gridX+1]->isPassable()) {
            sf::Vector2f tilePos = tiles[gridY][gridX+1]->getPosition();
            move(tilePos.x, tilePos.y, 1.f, 0.f, 60);
        }

    if (distance > 0.5f && moving) {
        sf::Vector2f direction = moveTarget - sprite.getPosition();
        sprite.move( direction * ((strider)?10.f:tiles[gridY][gridX]->getSpeed()) * deltaTime);
    }
    else if (moving) {
            moveTarget = {0.f, 0.f};
            timeSinceLastMove = 0.f;
            sprite.setTextureRect(sf::IntRect({0,sprite.getTextureRect().position.y},{60,60}));
            moving=false;
        }
}


void Player::draw(sf::RenderTarget& target, sf::RenderStates states) const {
    target.draw(sprite, states);
}

sf::Vector2f Player::getPosition() const {
    return sprite.getPosition();
}

sf::Vector2f Player::getVelocity() const {
    return movement;
}

void Player::setPosition(float x, float y) {
    sprite.setPosition({x, y});
}

bool Player::collides(const sf::FloatRect& other) const {
    if(sprite.getGlobalBounds().findIntersection(other))
        return true;
    return false;
}

bool Player::getMovePrereq() const {
    return timeSinceLastMove>=moveCooldown;
}

bool Player::isMoving() const {
    return moving;
}

sf::FloatRect Player::getBounds() const {
    return sprite.getGlobalBounds();
}

void Player::setHasStrider(bool has) {
    strider = has;
}

