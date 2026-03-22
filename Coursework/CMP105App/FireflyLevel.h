#pragma once
#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Firefly.h"

class FireflyLevel :
    public BaseLevel
{
public:
    FireflyLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
    ~FireflyLevel();
    void handleInput(float dt) override;
    void update(float dt);
    void render();
    bool getWon();
    void resetPositions();

private:
    Firefly fireflies[10];
    sf::Texture fireflyTex;
    bool won;
    
};