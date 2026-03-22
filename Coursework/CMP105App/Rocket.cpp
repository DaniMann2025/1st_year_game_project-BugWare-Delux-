#include "Rocket.h"

Rocket::Rocket()
{
    //Fire animation (warning phase)
    fire.addFrame(sf::IntRect(0, 0, 64, 64));
    fire.addFrame(sf::IntRect(64, 0, 64, 64));
    fire.addFrame(sf::IntRect(0, 64, 64, 64));
    fire.addFrame(sf::IntRect(64, 64, 64, 64));

    //Set frame speed to complete all frames in exactly warningDuration
    fire.setFrameSpeed(warningDuration / 4.0f); //4 frames over 3 seconds
    fire.setLooping(false);

    //Explosion animation
    explosion.addFrame(sf::IntRect(0, 128, 64, 64));
    explosion.addFrame(sf::IntRect(128, 128, 64, 64));
    explosion.setFrameSpeed(explosionDuration / 2.0f); //2 frames over 0.5 seconds
    explosion.setLooping(false);

    setSize(sf::Vector2f(64, 64));
    setCollisionBox(0, 0, 64, 64);

}

void Rocket::Destroyed()
{
    destroyed = true;
}

void Rocket::reset()
{
    destroyed = false;
    exploding = false;
    explosionComplete = false;
    shouldLoseLifeFlag = false;
    fire.reset();
    explosion.reset();
    warningTimer.restart();
}

void Rocket::setExploding(bool explode)
{
    exploding = explode;
    if (explode) {
        explosionTimer.restart();
        shouldLoseLifeFlag = true;
    }
}

void Rocket::update(float dt)
{
    if (destroyed) return;

    if (!exploding) {
       
        float progress = warningTimer.getElapsedTime().asSeconds() / warningDuration;
        int targetFrame = std::min(3, static_cast<int>(progress * 4));
        fire.setCurrentFrame(targetFrame);
        setTextureRect(fire.getCurrentFrame());

        //Automatically explode after warning duration
        if (warningTimer.getElapsedTime().asSeconds() >= warningDuration) {
            setExploding(true);
        }
    }
    else {
        //Update explosion animation
        explosion.animate(dt);
        setTextureRect(explosion.getCurrentFrame());

        //Check if explosion is complete
        if (explosionTimer.getElapsedTime().asSeconds() >= explosionDuration) {
            explosionComplete = true;
        }
    }
}