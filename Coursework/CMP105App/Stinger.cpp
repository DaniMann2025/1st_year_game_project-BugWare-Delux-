#include "Stinger.h"

Stinger::Stinger()
{

}

Stinger::~Stinger()
{

}



void Stinger::update(float dt)
{
	// Stinger Movement
	// - Should move horizontally at a constant velocity
	// - Collision Box should always be directly ontop of sprite
	// - Should register when flying off-screen
	move(velocity * dt);
	setCollisionBox(sf::FloatRect(getPosition().x, getPosition().y - 25, getSize().x, getSize().y + 50));

	if (getPosition().x > 1200)
	{
		_isAlive = false;
	}
}

void Stinger::init(sf::Vector2f(spawnPos), sf::Texture* stingerSprite)
{
	setTexture(stingerSprite);

	// Set Initial Properties
	setSize(sf::Vector2f(13, 10));
	setPosition(spawnPos);
	setVelocity(sf::Vector2f(600, 0));
	_isAlive = true;
}

bool Stinger::isAlive()
{
	return _isAlive;
}

void Stinger::kill()
{
	_isAlive = false;
}