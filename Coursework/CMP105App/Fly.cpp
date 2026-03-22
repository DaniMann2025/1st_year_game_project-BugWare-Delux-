#include "Fly.h"

sf::Texture Fly::flyTexture;

Fly::Fly()
{
	if (flyTexture.getSize().x == 0) {  // Check if texture isn't loaded yet
		if (!flyTexture.loadFromFile("gfx/Fly.png")) {
			std::cout << "Error - Failed to load \"Fly.png\"" << std::endl;
		}
	}

	setTexture(&flyTexture);
	setSize(sf::Vector2f(50, 50));
	setVelocity(sf::Vector2f(0, 0));
	_isAlive = true;
	spawnPos = sf::Vector2f(0, 0);  // Initialize spawn position
}

Fly::~Fly()
{

}

void Fly::setWindow(sf::RenderWindow* wnd)
{
	window = wnd;
	initialized = true;
	// Set initial position only when window is available
	if (window) {
		spawnPos = sf::Vector2f(
			(rand() % (window->getSize().x - 400)) + 200,
			(rand() % (window->getSize().y - 400)) + 200
		);
		setPosition(spawnPos);
	}
}

void Fly::update(float dt)
{
	if (window && (getPosition().x == 0 && getPosition().y == 0))
	{
		setPosition(spawnPos);
	}
	setCollisionBox(sf::FloatRect(getPosition().x, getPosition().y, getSize().x, getSize().y));
}

//when it's called it will spawn the flies
bool Fly::isAlive()
{
	return _isAlive;
}

void Fly::kill()
{
	_isAlive = false;
}

void Fly::revive()
{
	_isAlive = true;
	if (window) {
		spawnPos = sf::Vector2f(
			(rand() % (window->getSize().x - 400)) + 200,
			(rand() % (window->getSize().y - 400)) + 200
		);
		setPosition(spawnPos);
	}
}

