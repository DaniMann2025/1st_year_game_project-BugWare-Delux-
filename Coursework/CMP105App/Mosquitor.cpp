#include "Mosquitor.h"


Mosquitor::Mosquitor()
{
    //Normal animation frames
    mosqAnimate.addFrame(sf::IntRect(0, 0, 128, 128));
    mosqAnimate.addFrame(sf::IntRect(128, 0, 128, 128));
    mosqAnimate.addFrame(sf::IntRect(0, 128, 128, 128));
    mosqAnimate.addFrame(sf::IntRect(128, 128, 128, 128));
    mosqAnimate.addFrame(sf::IntRect(0, 256, 128, 128));
    mosqAnimate.addFrame(sf::IntRect(128, 256, 128, 128));
    mosqAnimate.setFrameSpeed(.125f / 10.f);

    //Destroyed animation frames
    destroyedAnimate.addFrame(sf::IntRect(0, 0, 200, 200));
    destroyedAnimate.addFrame(sf::IntRect(200, 0, 200, 200));
    destroyedAnimate.addFrame(sf::IntRect(0, 200, 200, 200));
    destroyedAnimate.addFrame(sf::IntRect(200, 200, 200, 200));
    destroyedAnimate.addFrame(sf::IntRect(0, 400, 200, 200));
    destroyedAnimate.addFrame(sf::IntRect(200, 400, 200, 200));
    destroyedAnimate.setFrameSpeed(0.75f);
    destroyedAnimate.setLooping(false); 
}

void Mosquitor::Destroyed() {
    if (!destroyed) {
        destroyed = true;
        destroyedAnimate.reset();
        setSize(sf::Vector2f(256 * 2, 256 * 2));
        explosionComplete = false;  
    }
}


void Mosquitor::update(float dt)
{
    if (destroyed) {
        if (!destroyedAnimate.getPlaying()) {
            explosionComplete = true;  //Mark as complete when animation finishes
        }
        else {
            //Animation still going
            destroyedAnimate.animate(dt);
            setTextureRect(destroyedAnimate.getCurrentFrame());
        }
    }
    else {
        //Play normal animation
        mosqAnimate.animate(dt);
        setTextureRect(mosqAnimate.getCurrentFrame());
    }
}

bool Mosquitor::isExplosionComplete() const {
    return explosionComplete;
}

void Mosquitor::reset() {
    destroyed = false;
    exploding = false;
    explosionComplete = false;
    currentFrame = 0;
    animationTimer = 0;
}