#pragma once

#include "Framework/GameObject.h"
#include "GameFrame.h"
#include "Framework/Input.h"
#include "Bg.h"
#include <iostream>
#include <SFML/Graphics.hpp>

class Spider : public GameObject
{
public:
    // Constructor & Deconstructor
    Spider(int numFlies = 8); // Default value for backward compatibility
    ~Spider();

    void setWindow(sf::RenderWindow* wnd);
    void handleInput(float dt) override;
    void update(float dt) override;
    void ateFly();
    int getAte();

    void setInput(Input* in);

    void resetAte();

private:
    sf::RenderWindow* window;
    Input* input;

    sf::Texture spriteSheet;
    Animation spiderStill;
    Animation spiderUp;
    Animation spiderRight;
    Animation spiderDown;
    Animation spiderLeft;
    Animation* currentAnimation;

    int spriteWidth;
    int spriteHeight;
    int _currentSprite;

    std::vector<float> size;
    std::vector<int> speed;

    int _fliesEaten;
    int numberFlies; // Non-static member variable
};