
#include "BugJumpEnemy.h"
using namespace std;

BugJumpEnemy::BugJumpEnemy() : GameObject(), enemyType("default")
{
    /* Setup walk animation.
    walk.addFrame(sf::IntRect(0, 0, 55, 108));
    walk.addFrame(sf::IntRect(55, 0, 55, 108));
    walk.addFrame(sf::IntRect(110, 0, 55, 108));
    walk.addFrame(sf::IntRect(165, 0, 55, 108));
    walk.addFrame(sf::IntRect(220, 0, 55, 108));
    walk.addFrame(sf::IntRect(275, 0, 55, 108));
    walk.addFrame(sf::IntRect(330, 0, 55, 108));
    walk.addFrame(sf::IntRect(385, 0, 55, 108));
    walk.setFrameSpeed(1.f / 10.f);*/
}

// enemy constructor and deconstructor
BugJumpEnemy::BugJumpEnemy(string type) : GameObject(), enemyType(type) {
    enemyType = type;
}

BugJumpEnemy::~BugJumpEnemy()
{
    //enemy stats
};

//update but nothing lmfao
void BugJumpEnemy::update(float dt, const sf::FloatRect& GrassHoppa, const sf::FloatRect& groundBounds)

{
    //walk.animate(dt);
    //setTextureRect(walk.getCurrentFrame());

}

void BugJumpEnemy::update(float dt)

{

}

//Beeee



// Default constructor for beeClass
beeClass::beeClass(string beeKnown) : BugJumpEnemy(), beeKnown(beeKnown) {
    // Additional initialization if needed
}

// Parameterized constructor for beeClass
beeClass::beeClass() : BugJumpEnemy(), beeKnown("default") {
    // Additional initialization if needed
}

// Destructor for beeClass
beeClass::~beeClass() {
    // Cleanup if needed
}

// Update function for beeClass
void beeClass::update(float dt) {
    // Call the base class update function
    BugJumpEnemy::update(dt);

    sf::Vector2f pos = getPosition();
    pos += velocity * dt;
    setPosition(pos);

}






//Grasshoppa

// Constructor
grasshopperClass::grasshopperClass() : BugJumpEnemy(), grasshopperKnown("default"), isJumping(false) {
    // Initialize the clock (it starts automatically)
}

// Parameterized constructor
grasshopperClass::grasshopperClass(string grasshopperKnown) : BugJumpEnemy(), grasshopperKnown(grasshopperKnown), isJumping(false) {
    // Initialize the clock (it starts automatically)
}

// Destructor for grasshopperClass
grasshopperClass::~grasshopperClass() {
    // Cleanup code (if needed)
}

void grasshopperClass::setGroundBounds(const sf::FloatRect& bounds) {
    groundBounds = bounds;
}

const sf::FloatRect& grasshopperClass::getGroundBounds() const {
    return groundBounds;
}

// Update function for GrassHoppa
void grasshopperClass::update(float dt, const sf::FloatRect& GrassHoppa, const sf::FloatRect& groundBounds) {
    BugJumpEnemy::update(dt, GrassHoppa, groundBounds);

    float HoppaGravity = 500.00f; // Gravity force
    float JumpHopp = -500.00f;    // Jump force (negative because SFML's Y-axis is inverted)

    //Check if 3 seconds have passed and the grasshopper is on the ground
    if (jumpClock.getElapsedTime().asSeconds() >= 3.0f && getCollisionBox().intersects(groundBounds)) {
        // Trigger the jump
        isJumping = true;
        jumpClock.restart(); // Restart the clock
        velocity.y = -JumpHopp; // Set initial jump velocity
    }



    // Apply gravity
    if (!isJumping) {
        velocity.y += HoppaGravity * dt;
    }

    // Apply velocity to position
    move(0, velocity.y * dt);

    // Check for ground collision
    if (getCollisionBox().intersects(groundBounds)) {
        // Stop falling and align with the ground
        setPosition(getPosition().x, groundBounds.top - getCollisionBox().height);
        velocity.y = 0; // Reset velocity when on the ground
        isJumping = false; // Reset jumping state
    }
}