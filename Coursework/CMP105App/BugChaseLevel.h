#pragma once

#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/Input.h"
#include "Framework/GameObject.h"
#include <string>
#include <iostream>
#include "BugChasePlayer.h"
#include "Bg.h"
#include "BugChaseEnemy.h"
#include "Framework/AudioManager.h"

class bugChaseLevel : public BaseLevel {
public:
    bugChaseLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
    ~bugChaseLevel();

    //used to reset the microgame once played
    bool getWon();
    void resetPositions();
    void restartGame();
    void increaseDifficulty();

    void handleInput(float dt) override;
    void update(float dt) override;
    void render() override;

private:
    // Game objects
    std::vector<bugChaseEnemy> enemies;
    int NUM_SPIDERS = 3;

    std::vector<sf::Vector2f> initialEnemyPositions;
    std::vector<sf::Vector2f> enemyDirections;

    bugChasePlayer newPlayer;
    const sf::Vector2f initialPlayerPos = sf::Vector2f(750, 750);
    bool won = true;

    // Textures
    sf::Texture spooderText;
    sf::Texture playerTexture;
    sf::Texture backgroundTexture;

    // Background
    Bg backgroundView;
};