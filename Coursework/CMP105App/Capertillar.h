#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"
class Capertillar :
    public GameObject
{
public:
    Capertillar();
    ~Capertillar();
    void slideR(float dt);
    void slideL(float dt);
protected: 
    Animation walk;
};

