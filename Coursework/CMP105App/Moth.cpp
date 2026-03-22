#include "Moth.h"

Moth::Moth() {
    srand(time(0));

    // Physics - more reasonable values
    scale = 100.f;  // Reduced from 200.f
    gravity = sf::Vector2f(0, 9.8f) * scale;
    setVelocity(0, 0);  // Start with zero velocity

    // Initialize appearance
    mothTe.loadFromFile("gfx/lunaMoth.png");
    setSize(sf::Vector2f(180, 135));
    setTexture(&mothTe);
    y = rand() % 675;
    x = 480;
    setPosition(x, y);
    setCollisionBox(sf::FloatRect(29, 52, 34, 19));

    mothAnim.addFrame(sf::IntRect(0, 0, 120, 90));
    mothAnim.addFrame(sf::IntRect(120, 0, 120, 90));
    setTextureRect(mothAnim.getCurrentFrame());
}

Moth::~Moth() {};

void Moth::update(float dt) {

    // Simplified physics - just apply gravity to velocity
    sf::Vector2f newVelocity = getVelocity() + gravity * dt;
    setVelocity(newVelocity);

    // Move based on velocity
    move(newVelocity * dt);

    // Check for collision with bottom of window
    float mothHeight = getSize().y;
    if (getPosition().y >= window->getSize().y - mothHeight) {
        setPosition(getPosition().x, window->getSize().y - mothHeight);
        setVelocity(sf::Vector2f(getVelocity().x, 0)); // Only stop vertical movement
    }


}

void Moth::handleInput(float dt) {
    if (input->isPressed(sf::Keyboard::Space) && getPosition().y > 0) {
        setVelocity(sf::Vector2f(0, -5.0f) * scale); // Stronger jump
        mothAnim.animate(dt);
        setTextureRect(mothAnim.getCurrentFrame());

    }
}

void Moth::setScale(float scaleX, float scaleY) {
    GameObject::setScale(scaleX, scaleY);

    // Update collision box
    float collWidth = 2000;
    float collHeight = 19 * scaleY;
    float collLeft = -1000;
    float collTop = 80 * scaleY;
    setCollisionBox(sf::FloatRect(collLeft, collTop, collWidth, collHeight));
}