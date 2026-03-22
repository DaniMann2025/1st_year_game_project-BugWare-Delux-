#pragma once
#include "Framework/GameObject.h"
#include <SFML/Graphics.hpp>

class BugJumpPlayer : public GameObject {
public:
    BugJumpPlayer();
    ~BugJumpPlayer();

    void handleInput(float dt, const sf::FloatRect& Playershow, const sf::FloatRect& groundBounds);
    void update(float dt, const sf::FloatRect& Playershow, const sf::FloatRect& groundBounds); // Pass ground collision box
    void setInput(Input* in) { input = in; }


private:
    float velocityY = 0; // Vertical velocity
    float gravity = 600.00f; // Gravity strength
    float jumpStrength = 600.00f; // Jump strength
    bool isOnGround = true; // Whether the player is on the ground
    Input* input;
};