#include "PlayerPaddle.h"


PlayerPaddle::PlayerPaddle()
{
    walk.addFrame(sf::IntRect(0, 0, 32, 64));
    walk.addFrame(sf::IntRect(32, 0, 32, 64));
    walk.setFrameSpeed(1.f / 10.f);

    setTextureRect(sf::IntRect(0, 0, 32, 64));
}

PlayerPaddle::~PlayerPaddle() {}

void PlayerPaddle::handleInput(float dt) {

    if (input->isKeyDown(sf::Keyboard::W)) {
        move(0, -600 * dt);
        walk.animate(dt);
        setTextureRect(walk.getCurrentFrame());
    }
    else if (input->isKeyDown(sf::Keyboard::S)) {
        move(0, 600 * dt);
        walk.animate(dt);
        setTextureRect(walk.getCurrentFrame());
    }
    else {
        //When no key is pressed, reset to the first frame
        setTextureRect(sf::IntRect(0, 0, 32, 64));
    }
}

void PlayerPaddle::update(float dt)
{

}
