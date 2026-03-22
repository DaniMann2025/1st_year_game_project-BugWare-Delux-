#pragma once
#include "Framework/GameObject.h"
#include <string>
using namespace std;

class BugJumpEnemy : public GameObject {
public:
    BugJumpEnemy();
    BugJumpEnemy(string type);
    ~BugJumpEnemy();

    void update(float dt);
    void update(float dt, const sf::FloatRect& GrassHoppa, const sf::FloatRect& groundBounds);

    string enemyType;
};

//Bee Class thats been inherited by the enemy
class beeClass : public BugJumpEnemy {
public:
    beeClass();
    beeClass(string beeKnown);
    ~beeClass();

    void update(float dt);

    string beeKnown;
};

//BEE



//Grasshopper Class thats been inherited by the enemy
class grasshopperClass : public BugJumpEnemy {
public:
    grasshopperClass();
    grasshopperClass(string grasshopperKnown);
    ~grasshopperClass();

    void update(float dt, const sf::FloatRect& GrassHoppa, const sf::FloatRect& groundBounds);


    string grasshopperKnown;

    const sf::FloatRect& getGroundBounds() const;
    void setGroundBounds(const sf::FloatRect& bounds);

private:
    sf::FloatRect groundBounds;
    sf::Clock jumpClock; // SFML Clock to track time since last jump
    bool isJumping;      // Track if the grasshopper is currently jumping
};

//Grasshopper



