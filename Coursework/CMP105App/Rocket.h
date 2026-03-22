#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"

class Rocket : public GameObject
{
public:
    Rocket();

    void Destroyed();
    void reset();
    void setExploding(bool exploding);
    void update(float dt);

   
    void setShouldLoseLife(bool val) { shouldLoseLifeFlag = val; }
    bool shouldLoseLife() const { return shouldLoseLifeFlag; }

    bool isDestroyed() const { return destroyed; }
    bool isExploding() const { return exploding; }
    bool isExplosionComplete() const { return explosionComplete; }
    float getWarningProgress() const { return warningTimer.getElapsedTime().asSeconds() / warningDuration; } //Warning calculation

private:
    bool destroyed = false;
    bool exploding = false;
    bool explosionComplete = false;
    bool shouldLoseLifeFlag = false; 

    sf::Clock warningTimer;
    sf::Clock explosionTimer;
    float warningDuration = 3.0f; //Time you have to destroy rocket
    float explosionDuration = 0.5f;

    Animation fire;
    Animation explosion;
};