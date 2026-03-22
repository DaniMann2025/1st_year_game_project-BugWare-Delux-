#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"
class TaxLetter :
    public GameObject
{
public:
    TaxLetter();
    ~TaxLetter();
    bool dead;
    void fall(float dt);
protected:
    Animation walk;
};

