#pragma once
#ifndef TILE_FACTORY_H
#define TILE_FACTORY_H

#include <memory>
#include <unordered_map>
#include <functional>
#include "Tile.h"

class TileFactory {
public:
    explicit TileFactory(const sf::Texture& texture);
    std::vector<std::vector<std::unique_ptr<Tile>>> generateTiles();
    void generateTileStates(const int& difficulty);
    void setTileStates(const std::vector<std::vector<char>>& newTileStates);
    std::vector<std::vector<char>> getTileStates();
    sf::Vector2i getStart() const;
    sf::Vector2i getEnd() const;

private:
    std::unordered_map<char, std::function<std::unique_ptr<Tile>(float, float)>> factoryMap;
    std::vector<std::vector<char>> tileStates;
    sf::Vector2i startTile, endTile;
};

#endif // TILE_FACTORY_H