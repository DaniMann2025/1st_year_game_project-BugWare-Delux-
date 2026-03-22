#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"
class Lives :
    public GameObject
{
private:
    sf::Texture livesTe;
    Animation livesAnim;
public:
    Lives();
    ~Lives();
    void updateLives(int lives, float dt);
};