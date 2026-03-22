#pragma once
#include "Framework/BaseLevel.h"
#include <SFML/Graphics.hpp>
#include "Framework/Collision.h"
#include "Moth.h"
#include "Light.h"
#include "Bg.h";
class FlappyMothLevel :
    public BaseLevel
{
private:
    Moth moth;
    Light lightBack;
    sf::CircleShape lightFront;
    bool won;
    sf::CircleShape circle;
    Bg bg;
    sf::Texture bgTe;
    


    float sizeReduce = 1.0f; // will be used to reduce the size of the moon
    
    

public:
    FlappyMothLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
    ~FlappyMothLevel();
    void handleInput(float dt) override;
    void update(float dt);
    void render();
    bool getWon();
    void increaseDifficulty();
};