#include <iostream>
#include <SFML/Window.hpp>
#include <SFML/Graphics.hpp>
#include <vector>
#include <fstream>
#include <filesystem>
#include <cmath>
#include "TileFactory.h"
#include "EnemySpawner.h"
#include "Player.h"
#include "Bullet.h"
#include "Enemy.h"

int runLauncher(bool gameOver);
void game(sf::RenderWindow& mainWindow, const std::string& path);
void handleBulletLogic(sf::RenderWindow& mainWindow, const std::vector<std::vector<std::unique_ptr<Tile>>>& tiles, std::vector<std::shared_ptr<Enemy>>& enemies, std::vector<Bullet>& bullets, float& deltaTime, bool savage);
void saveToFile(const std::string& path, const std::vector<std::vector<char>>& tileStates,const std::vector<std::shared_ptr<Enemy>>& enemies, const std::array<int,7>& stats);
std::tuple<bool, std::vector<std::vector<char>>, std::array<int,7>, std::vector<std::pair<char, sf::Vector2i>>> loadFromFile(const std::string& path);

int main() {
    std::srand(std::time(nullptr));
    runLauncher(false);
}

int runLauncher(bool gameOver) {

    sf::RenderWindow window(sf::VideoMode({960, 540}), "Menu", sf::Style::Titlebar | sf::Style::Close);
    window.setFramerateLimit(30);

    sf::Font font;
    if (!font.openFromFile("assets/FFFFORWA.ttf")) {
        return -1;
    }

    sf::Text gameOverText(font, "", 30);
    if (gameOver) {
        gameOverText.setString("Game Over");
        gameOverText.setFillColor(sf::Color(102,13,13));
        gameOverText.setOutlineColor(sf::Color::Red);
        gameOverText.setOutlineThickness(2);
        gameOverText.setPosition(sf::Vector2f(480, 100));
        sf::FloatRect bounds = gameOverText.getLocalBounds();
        gameOverText.setOrigin({bounds.position.x + bounds.size.x / 2.f,
               bounds.position.y + bounds.size.y / 2.f});
    }

    sf::Text labelSave(font, "Save Path: ", 20);
    labelSave.setPosition({50, 180});
    labelSave.setFillColor(sf::Color::Black);

    sf::RectangleShape inputBoxSave(sf::Vector2f(860, 30));
    inputBoxSave.setPosition({50, 208});
    inputBoxSave.setFillColor(sf::Color(240, 240, 240));

    sf::Text textSave(font,"", 18);
    textSave.setPosition({55, 216});
    textSave.setFillColor(sf::Color::Black);

    // Przycisk
    sf::RectangleShape startButton(sf::Vector2f(150, 60));
    startButton.setPosition({50, 300});
    startButton.setFillColor(sf::Color(24,35,82));
    startButton.setOutlineColor(sf::Color(22,28,54));
    startButton.setOutlineThickness(6);

    sf::Text startText(font, "START", 24);
    startText.setFillColor(sf::Color(255,254,155));
    sf::FloatRect bounds = startText.getLocalBounds();
    sf::Vector2f origin = {
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
    };
    startText.setOrigin(origin);

    startText.setPosition({
    startButton.getPosition().x + startButton.getSize().x / 2.f,
    startButton.getPosition().y + startButton.getSize().y / 2.f
});

    std::string inputSavePath;
    bool saveBoxActive = false;


    while (window.isOpen()) {

        while (auto const event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (event->is<sf::Event::MouseButtonPressed>()) {
                sf::Vector2f mousePos = static_cast<sf::Vector2f>(sf::Mouse::getPosition(window));

                if (inputBoxSave.getGlobalBounds().contains(mousePos)) {
                    saveBoxActive = true;
                    textSave.setFillColor(sf::Color::Black);
                }
                else saveBoxActive = false;

                if (startButton.getGlobalBounds().contains(mousePos)) {
                    std::fstream saveFile(inputSavePath, std::ios::in | std::ios::out | std::ios::app);

                    if (!saveFile.fail()&&(std::filesystem::path(inputSavePath).extension() == ".txt"||std::filesystem::path(inputSavePath).extension() == ".sav"||std::filesystem::path(inputSavePath).extension() == ".data")){
                            auto gameWindow = sf::RenderWindow(sf::VideoMode({960,540}), "Game", sf::Style::Titlebar | sf::Style::Close);
                            std::string path = inputSavePath;
                            saveFile.close();
                            window.close();
                            gameWindow.setFramerateLimit(60);
                            game(gameWindow, path);
                        }
                    else {
                            textSave.setFillColor(sf::Color::Red);
                            saveFile.close();
                            try {
                                if (std::filesystem::file_size(inputSavePath) == 0)
                                    std::filesystem::remove(inputSavePath);} catch (...) { }
                    }
                }
            }

            if (event->is<sf::Event::TextEntered>()) {
                const auto* textEvent = event->getIf<sf::Event::TextEntered>();

                char32_t unicode = textEvent->unicode;

                if (unicode == 8) {
                    if (saveBoxActive && !inputSavePath.empty())
                        inputSavePath.pop_back();
                }   else if (saveBoxActive && textSave.getString().getSize()<=33&& unicode >= 32 && unicode <= 126) // Znak ASCII
                        inputSavePath += static_cast<char>(unicode);

                textSave.setString(inputSavePath);
            }
        }

        window.clear(sf::Color::White);
        window.draw(labelSave);
        window.draw(inputBoxSave);
        window.draw(textSave);
        window.draw(startButton);
        window.draw(startText);
        window.draw(gameOverText);
        window.display();
    }

    return 0;
}

void game(sf::RenderWindow& mainWindow, const std::string& path) {

    bool isPaused=false;
    float deltaTime=0.0f;

    sf::Texture terrainTexture("assets/terrain.png");
    sf::Texture playerTexture("assets/player.png");
    sf::Texture miscTexture("assets/misc.png");
    sf::Texture enemyTexture("assets/enemy.png");
    sf::Clock clock;

    sf::Sprite fog(miscTexture);
    fog.setTextureRect(sf::IntRect{{60,0},{1920,1080}});
    fog.setOrigin(fog.getLocalBounds().getCenter());

    std::vector<Bullet> bullets;
    float shootCooldown = 1.0f;
    float timeSinceLastShot = 0.f;

    //HP DMG ATK LEVEL STRIDER SAVAGE SEER
    std::array<int,7> stats {3,1,1,1,0,0,0};

    sf::Font font;
    if (!font.openFromFile("assets/FFFFORWA.ttf")) {
        return;
    }
    sf::Text statText(font, "LEVEL 1\n\nHP: 3\nDMG: 1\nATK: 1", 15);
    statText.setPosition({30, 30});
    statText.setFillColor(sf::Color(255, 255, 255, 128));
    statText.setOutlineColor(sf::Color(0, 0, 0, 128));
    statText.setOutlineThickness(2);
    auto updateStats = [&statText,&shootCooldown](std::array<int,7>& stats) {
        shootCooldown = 1.0f - (1.0f - 0.01f) * (stats[2]/(stats[2] + 20.0f));
        statText.setString("LEVEL " + std::to_string(stats[3]) + "\n\nHP: " + std::to_string(stats[0]) + "\nDMG: " + std::to_string(stats[1]) + "\nATK: " + std::to_string(stats[2])
        + '\n' + ((stats[4]==1)?"\nStrider":"") + ((stats[5]==1)?"\nSavage":"") + ((stats[6]==1)?"\nSeer":""));
    };

    sf::Text enemyText(font, "Enemies left: ", 15);
    enemyText.setPosition({30, 510});
    enemyText.setFillColor(sf::Color(255, 0, 0, 128));
    enemyText.setOutlineColor(sf::Color(0, 0, 0, 128));
    enemyText.setOutlineThickness(2);

    TileFactory tilefactory(terrainTexture);
    std::vector<std::vector<std::unique_ptr<Tile>>> tiles;
    std::vector<std::shared_ptr<Enemy>> enemies;

    auto load = loadFromFile(path);
    if (std::get<0>(load)) {
        tilefactory.setTileStates(std::get<1>(load));
        stats=std::get<2>(load);
        updateStats(stats);
    }
    else tilefactory.generateTileStates(stats[3]);
    tiles=tilefactory.generateTiles();

    EnemySpawner enemyspawner(enemyTexture,stats[3],tiles);
    if (std::get<0>(load)==true) enemies = enemyspawner.spawnFromPreset(std::get<3>(load));
    else enemies = enemyspawner.spawnEnemies(tiles);

    Player player(playerTexture,tilefactory.getStart().x*60+30,tilefactory.getStart().y*60+30,tiles);
    player.setHasStrider(stats[4]==1);

    //-----------------------------------------------------------------------------------------------------------------------------------
    // Game loop

    while (mainWindow.isOpen()) {

        if (isPaused)
        {
            clock.restart();
            deltaTime = 0.f;
        }
        else
        {
            deltaTime = clock.restart().asSeconds();
            deltaTime = std::min(deltaTime, 0.1f);
        }
        timeSinceLastShot += deltaTime;

        while (auto const event = mainWindow.pollEvent()) {
            if (event->is<sf::Event::Closed>()) {
                mainWindow.close();
            }
            if (event->is<sf::Event::FocusLost>()){
                isPaused = true;
            }
            if (event->is<sf::Event::FocusGained>()){
                isPaused = false;
            }
        }

        int livingEnemies = std::count_if(enemies.begin(), enemies.end(),
        [](const std::shared_ptr<Enemy>& enemy) {
            return !enemy->isDead();
        });
        enemyText.setString(((livingEnemies)==0?"No undead detected":""));

        if (!player.isMoving()){

            if (tiles[player.getPosition().y/60][player.getPosition().x/60]->specialType==1) {
                if (livingEnemies==0) {
                    tilefactory.generateTileStates(stats[3]);
                    tiles = tilefactory.generateTiles();
                    player.setPosition(tilefactory.getStart().x*60+30,tilefactory.getStart().y*60+30);
                    bullets.clear();
                    enemies.clear();
                    stats[3]++;
                    enemies = enemyspawner.spawnEnemies(tiles);
                    updateStats(stats);
                    saveToFile(path,tilefactory.getTileStates(),enemies,stats);
                }
            }
            else if (tiles[player.getPosition().y/60][player.getPosition().x/60]->specialType==2&&!tiles[player.getPosition().y/60][player.getPosition().x/60]->isActivated()) {
                tiles[player.getPosition().y/60][player.getPosition().x/60]->activateTile();
                stats[std::rand()%3]++;
                updateStats(stats);
            }
            else if (tiles[player.getPosition().y/60][player.getPosition().x/60]->specialType==3&&!tiles[player.getPosition().y/60][player.getPosition().x/60]->isActivated()) {
                tiles[player.getPosition().y/60][player.getPosition().x/60]->activateTile();
                stats[0]-=(stats[3]/10+1);
                updateStats(stats);
            }
            else if (tiles[player.getPosition().y/60][player.getPosition().x/60]->specialType==4&&!tiles[player.getPosition().y/60][player.getPosition().x/60]->isActivated()) {
                tiles[player.getPosition().y/60][player.getPosition().x/60]->activateTile();
                stats[0]++;
                stats[1]++;
                stats[2]++;
                if (!(stats[4]==1&&stats[5]==1&&stats[6]==1)) {
                    int chosenStat;
                    do {
                        chosenStat=(std::rand()%3)+4;
                    } while (stats[chosenStat]==1);
                    stats[chosenStat]=1;
                    if (stats[4]==1) player.setHasStrider(true);
                }
                updateStats(stats);
            }
        }

        player.update(deltaTime);
        fog.setPosition(player.getPosition());

        for (auto& foe : enemies) {
            Enemy* enemy = foe.get();
            enemy->update(deltaTime);
            int playerGridX = static_cast<int>(player.getPosition().x / 60);
            int playerGridY = static_cast<int>(player.getPosition().y / 60);
            int enemyGridX = static_cast<int>(enemy->getPosition().x / 60);
            int enemyGridY = static_cast<int>(enemy->getPosition().y / 60);
            if (enemyGridX==playerGridX&&enemyGridY==playerGridY) {
                if (!enemy->isDead()) {
                    stats[0]-=(enemy->getDamage()+(enemy->getHealth()/2));
                    updateStats(stats);
                    enemy->takeDamage(enemy->getHealth());
                }
            }
        }

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scancode::Space) && !player.isMoving() && player.getMovePrereq() && timeSinceLastShot >= shootCooldown) {
            bullets.emplace_back(player.getPosition(), player.getVelocity(),miscTexture, stats[1]);
            timeSinceLastShot = 0.f;
        }
        handleBulletLogic(mainWindow,tiles,enemies,bullets,deltaTime,static_cast<bool>(stats[5]));

        if (stats[0]<=0) {
            mainWindow.close();
            runLauncher(true);
        }

        mainWindow.clear();
        for (auto& tileRow : tiles)
            for (auto& tile : tileRow)
                mainWindow.draw(*tile);
        for (auto& enemy : enemies) mainWindow.draw(*enemy);
        if (player.getVelocity()==sf::Vector2f{0.f,0.f}||player.getVelocity()==sf::Vector2f{0.f,1.f}) {
            mainWindow.draw(player);
            for (const Bullet& bullet : bullets)
                mainWindow.draw(bullet);
        }
        else {
            for (const Bullet& bullet : bullets)
                mainWindow.draw(bullet);
            mainWindow.draw(player);
        }
        if (!stats[6]==1) mainWindow.draw(fog);
        mainWindow.draw(statText);
        mainWindow.draw(enemyText);
        mainWindow.display();

    }
}

void handleBulletLogic(sf::RenderWindow& mainWindow, const std::vector<std::vector<std::unique_ptr<Tile>>>& tiles,
    std::vector<std::shared_ptr<Enemy>>& enemies, std::vector<Bullet>& bullets, float& deltaTime, bool savage) {
    for (Bullet& bullet : bullets) {

        bullet.update(deltaTime);
        sf::FloatRect bulletBounds = bullet.getBounds();
        for (auto& row : tiles) {
            for (auto& tilePtr : row) {
                Tile* tile = tilePtr.get();

                if (tile->getBounds().findIntersection(bulletBounds)) {
                    if (tile->isActivable()&&tile->specialType==0) {
                        if (!savage) bullet.toDelete = true;
                        tile->activateTile();
                    }
                }
            }
        }
        for (auto &foe : enemies) {
                Enemy* enemy = foe.get();
            if (enemy->getBounds().findIntersection(bulletBounds)) {
                if (!enemy->isDead()) {
                    bullet.toDelete = true;
                    enemy->takeDamage(bullet.getDamage());
                }
            }
        }
    }
    bullets.erase(
    std::remove_if(bullets.begin(), bullets.end(),
        [&](const Bullet& b) {
            return b.toDelete || b.isOffScreen(mainWindow);
        }),
    bullets.end()
    );
}

void saveToFile(const std::string& path,const std::vector<std::vector<char>>& tileStates,const std::vector<std::shared_ptr<Enemy>>& enemies, const std::array<int,7>& stats) {
    std::ofstream saveFile(path, std::ios::out | std::ios::trunc);

    for (auto& tileRow : tileStates) {
        for (auto& tile : tileRow) {
            saveFile<<tile;
        }
        saveFile<<"\n";
    }

    for (int i :stats) saveFile<<i<<':';
    saveFile<<"\n";

    for (const auto& foe : enemies) {
        sf::Vector2f pos = foe->getPosition();
        saveFile<<foe->getType()<<":"<<static_cast<int>(pos.x/60)<<":"<<static_cast<int>(pos.y/60)<<":";
    }
    saveFile<<".\n";
    saveFile.close();
}
std::tuple<bool, std::vector<std::vector<char>>, std::array<int,7>, std::vector<std::pair<char, sf::Vector2i>>> loadFromFile(const std::string& path) {
    std::ifstream loadFile(path);
    std::vector<std::vector<char>> tileStates;
    std::vector<std::pair<char, sf::Vector2i>> enemies;
    std::array<int,7> stats {0,0,0,0,0,0,0};

    std::tuple<bool, std::vector<std::vector<char>>, std::array<int,7>, std::vector<std::pair<char, sf::Vector2i>>> err = {false, {}, {}, {}};

    if (!loadFile.is_open()) return err;

    char c;
            for (int i = 0; i < 9; i++) {
                std::vector<char> tileRow;
                for (int j = 0; j < 16; j++) {
                    if (loadFile>>c) tileRow.push_back(c);
                    else return err;
                }
                tileStates.push_back(tileRow);
                if (tileRow.size() != 16)
                    return err;
            }
        if (tileStates.size() != 9)
            return err;

    for (int i = 0; i < 7; i++) {
        std::string stat;
        if (!std::getline(loadFile, stat, ':')) return err;

        try {
            stats[i] = std::stoi(stat);
        } catch (...) {
            return err;
        }
    }
    loadFile.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    for (int i=0;i<135;i++) {
        std::string typeStr, xStr, yStr;
        if (!std::getline(loadFile, typeStr, ':')) break;
        if (!typeStr.empty() && typeStr.starts_with('.')) break;

        if (!std::getline(loadFile, xStr, ':')) return err;
        if (!std::getline(loadFile, yStr, ':')) return err;

        try {
            char type = static_cast<char>(std::stoi(typeStr));
            int x = std::stoi(xStr);
            int y = std::stoi(yStr);
            enemies.push_back({type, {x, y}});
        } catch (...) {
            return err;
        }
    }

    loadFile.close();

    return {true, tileStates, stats, enemies};
}

