#include "bugChasePlayer.h"


bugChasePlayer::bugChasePlayer()
{
	walk.addFrame(sf::IntRect(0, 0, 120, 108));
	walk.addFrame(sf::IntRect(116, 0, 119, 108));
	walk.addFrame(sf::IntRect(235, 0, 119, 108));
	
	walk.setFrameSpeed(1.f / 10.f);
}

bugChasePlayer::~bugChasePlayer()
{
    setTextureRect(sf::IntRect(0, 0, 120, 108));
}

void bugChasePlayer::handleInput(float dt) {

    if (input->isKeyDown(sf::Keyboard::D)) {
        move(velocity.x * dt, 0);
        walk.animate(dt);
        setTextureRect(walk.getCurrentFrame());
    }
    else if (input->isKeyDown(sf::Keyboard::A)) {
        move(-velocity.x * dt, 0);
        walk.animate(dt);
        setTextureRect(walk.getCurrentFrame());
    }
    else if (input->isKeyDown(sf::Keyboard::W)) {
        move(0, -velocity.y * dt);
        walk.animate(dt);
        setTextureRect(walk.getCurrentFrame());
    }
    else if (input->isKeyDown(sf::Keyboard::S)) {
        move(0, velocity.y * dt);
        walk.animate(dt);
        setTextureRect(walk.getCurrentFrame());
    }
    else {
        // When no key is pressed, reset to the first frame
        setTextureRect(sf::IntRect(0, 0, 120, 108));
    }
}

void bugChasePlayer::update(float dt)
{
	
}
