#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"

class GunPOV : public GameObject
{
public:
    GunPOV();
    ~GunPOV();

    void handleInput(float dt);
    void update(float dt);

private:
    Animation shoot;
    bool isShooting;
};