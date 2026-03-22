#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h";
#include <ctime>;
#include "Framework/VectorHelper.h"
#include "Framework/Collision.h"
#include "Light.h"
#include "Framework/AudioManager.h"

class Muncher : public GameObject
{

private:
    Animation Munchering;
    sf::Texture MuncheringTexture;

public:

    Muncher();
    ~Muncher();
    void update(float dt);
};

