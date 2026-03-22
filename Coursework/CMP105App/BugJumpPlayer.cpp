#include "BugJumpPlayer.h"
#include <iostream>

BugJumpPlayer::BugJumpPlayer()
{
    velocityY = 0;
    isOnGround = true;
    input = nullptr;
}
// getElsapsedTime().asSeconds
BugJumpPlayer::~BugJumpPlayer()
{
}

void BugJumpPlayer::handleInput(float dt, const sf::FloatRect& Playershow, const sf::FloatRect& Ground) {



    if (input->isKeyDown(sf::Keyboard::D)) {
        move(velocity.x * dt, 0);
    }

    if (input->isKeyDown(sf::Keyboard::A)) {
        move(-velocity.x * dt, 0);
    }

    if (input->isKeyDown(sf::Keyboard::Space) && isOnGround) {
        velocityY = -jumpStrength; // Set upward velocity

        isOnGround = false; // Player is no longer on the ground


        //void jumpActive(float dt);
    }
}

void BugJumpPlayer::update(float dt, const sf::FloatRect& Playershow, const sf::FloatRect& groundBounds)
{
    // Apply gravity
    velocityY += gravity * dt;

    // Update position
    move(0, velocityY * dt);

    // Check for ground collision
    if (getCollisionBox().intersects(groundBounds))
    {
        // Stop falling and align with the ground
        velocityY = 0;
        setPosition(getPosition().x, groundBounds.top - getCollisionBox().height);
        isOnGround = true;
    }
}

