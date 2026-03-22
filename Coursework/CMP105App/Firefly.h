#pragma once
#include "GameFrame.h"
#include "Framework/AudioManager.h"

class Firefly :
    public GameFrame
{
private:
    bool on;
    bool onPrior;//detects if the on variable matches its current value to its value in the last iteration of the game loop
    sf::Texture fireflyTex;
    Animation fireflyDark;
    Animation fireflyLight;
    Animation* currentAnimation;
    AudioManager sound;

public:
    Firefly();
    ~Firefly();

    bool getOn();

    void setOn(bool newOn);
    void updateAp(float dt);
    void handleInput();

    void randomiseOn();
    bool checkWon(Firefly fireflies[10]);
    void off();
};