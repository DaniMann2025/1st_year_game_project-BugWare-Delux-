#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h";
#include <ctime>;
#include "Framework/VectorHelper.h"
#include "Framework/Collision.h"
#include "Light.h"
#include "Framework/AudioManager.h"
#include <iostream>


class Moth :
    public GameObject
{
private:
    sf::Texture mothTe;
    Animation mothAnim;
    float x;
    float y;
    float scale;
    sf::Vector2f gravity;



    float sizeReduce;
    
    

public:
    Moth();
    ~Moth();

    void update(float dt);
    void handleInput(float dt);
    bool checkCollision(Light* light);
    void setScale(float scaleX, float scaleY);
};
