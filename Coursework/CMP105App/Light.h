#pragma once
#include "Framework/GameObject.h"
#include "Framework/VectorHelper.h"
#include <iostream>
#include <ctime>


class Light :
    public GameObject
{
private:
    sf::Texture lightTe;
    //float x;
    float y;
    sf::Vector2f top;
    sf::Vector2f middle;
    sf::Vector2f bottom;
    sf::Vector2f direction;
    float speed;
    float accel;
    int directionControl;
    sf::Vector2f target;
    bool travelDown;
    sf::Vector2f originalSize;
   
public:
    Light();
    ~Light();
    void update(float dt);

    void setScale(float scaleX, float scaleY);
};