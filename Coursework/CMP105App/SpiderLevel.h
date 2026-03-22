#pragma once

#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/Collision.h"
#include "Bg.h"
#include "Spider.h"
#include "Fly.h"

class SpiderLevel : public BaseLevel
{
public:

    SpiderLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
    ~SpiderLevel();

    bool isWin();
    void handleInput(float dt);
    void update(float dt);
    void render();

    //used to reset the microgame once played
    void resetPositions();
    void restartGame();
    void increaseDifficulty();

private:
    int NUM_FLIES = 3; //This will spawn the number of flies on screen and will be controlled from difficulty increase

    AudioManager sfx;
    sf::Texture backgroundTexture;
    Bg background;
    Spider spidery;
    std::vector<Fly> flies;
    bool _isWin;
    int numberFlies;
    sf::Texture flyTexture;
};