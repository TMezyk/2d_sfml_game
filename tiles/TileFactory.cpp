#include "TileFactory.h"

#include "GrassTile.h"
#include "WaterTile.h"
#include "WallTile.h"
#include "PlayerStartTile.h"
#include "FinishTile.h"
#include "BuffTile.h"
#include "EnemyTile.h"
#include "SuperBuffTile.h"
#include "TreeTile.h"
#include "SuperWallTile.h"

TileFactory::TileFactory(const sf::Texture& texture)
{
    factoryMap[65] = [&texture](float x, float y) {
        return std::make_unique<GrassTile>(x, y, texture);
    };

    factoryMap[66] = [&texture](float x, float y) {
        return std::make_unique<WaterTile>(x, y, texture);
    };

    factoryMap[67] = [&texture](float x, float y) {
        return std::make_unique<TreeTile>(x, y, texture);
    };

    factoryMap[68] = [&texture](float x, float y) {
        return std::make_unique<WallTile>(x, y, texture);
    };

    factoryMap[85] = [&texture](float x, float y) {
        return std::make_unique<SuperWallTile>(x, y, texture);
    };

    factoryMap[86] = [&texture](float x, float y) {
        return std::make_unique<SuperBuffTile>(x, y, texture);
    };

    factoryMap[87] = [&texture](float x, float y) {
        return std::make_unique<EnemyTile>(x, y, texture);
    };

    factoryMap[88] = [&texture](float x, float y) {
        return std::make_unique<BuffTile>(x, y, texture);
    };

    factoryMap[89] = [&texture](float x, float y) {
        return std::make_unique<PlayerStartTile>(x, y, texture);
    };

    factoryMap[90] = [&texture](float x, float y) {
        return std::make_unique<FinishTile>(x, y, texture);
    };
}

std::vector<std::vector<std::unique_ptr<Tile>>> TileFactory::generateTiles() {

    std::vector<std::vector<std::unique_ptr<Tile>>> tiles;

    for (int i = 0; i < 9; i++) {
        std::vector<std::unique_ptr<Tile>> tileRow;
        for (int j = 0; j < 16; j++) {
            auto it = factoryMap.find(tileStates[i][j]);
            if (it != factoryMap.end()) tileRow.push_back(it->second(60 * j, 60 * i));
            else tileRow.push_back(factoryMap.at(0)(60 * j, 60 * i));
        }
        tiles.push_back(std::move(tileRow));
    }
    return tiles;
}

sf::Vector2i TileFactory::getStart() const {
    return startTile;
}

sf::Vector2i TileFactory::getEnd() const {
    return endTile;
}

void TileFactory::generateTileStates(const int& difficulty) {
    tileStates.clear();

    do
    startTile = { std::rand()%16, std::rand()%9 };
    while (startTile.x == 0 || startTile.x == 15 || startTile.y == 0 || startTile.y == 8);

    do
        endTile = { std::rand()%16, std::rand()%9 };
    while (endTile.x==startTile.x&&endTile.y==startTile.y);
    sf::Vector2i buffTile;

    do
        buffTile = { std::rand()%16, std::rand()%9 };
    while (buffTile.x==startTile.x&&buffTile.y==startTile.y||buffTile.x==endTile.x&&buffTile.y==endTile.y);

    for (int i = 0; i < 9; i++) {
        std::vector<char> stateRow;
        for (int j = 0; j < 16; j++) {
            char tile = std::rand() % 4 + 65;
            if (tile==68) tile=((std::rand()%4==0)?85:68);
            stateRow.push_back(tile);
        }
        tileStates.push_back(stateRow);
    }

    int maxEnemies = (std::rand()%(3+difficulty/10)+1);

    for (int i = 0; i<maxEnemies; i++ ) {
        tileStates[std::rand()%9][std::rand()%16] = 87;
    }

    for (int i = -1; i<2; i++) {
        tileStates[startTile.y+i][startTile.x]=std::rand()%3+65;
        tileStates[startTile.y][startTile.x+i]=std::rand()%3+65;
        tileStates[startTile.y+i][startTile.x+i]=std::rand()%3+65;
        tileStates[startTile.y+i][startTile.x-i]=std::rand()%3+65;
    }

    tileStates[buffTile.y][buffTile.x]=(std::rand()%3==0)?88:86;
    tileStates[startTile.y][startTile.x]=89;
    tileStates[endTile.y][endTile.x]=90;
}

void TileFactory::setTileStates(const std::vector<std::vector<char>>& newTileStates) {
    for (int i = 0; i < 9; i++) {
        for (int j = 0; j < 16; j++) {
            if (newTileStates[i][j] == 89) {
                startTile.x = j;
                startTile.y = i;
            }
            else if (newTileStates[i][j] == 90) {
                endTile.x = j;
                endTile.y = i;
            }
        }
    }
    tileStates = newTileStates;
}

std::vector<std::vector<char>> TileFactory::getTileStates() {
    return tileStates;
}
