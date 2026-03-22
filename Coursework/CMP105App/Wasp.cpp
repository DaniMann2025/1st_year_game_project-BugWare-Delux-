#include "Wasp.h"

Wasp::Wasp()
{
	// Load Sprite Sheet
	if (!spriteSheet.loadFromFile("gfx/waspSpriteSheet.png"))
	{
		std::cout << "Error - Failed to load \"gfx/waspSpriteSheet.png\"" << std::endl;
	}

	setTexture(&spriteSheet);

	// Calculate Animation Frames
	spriteWidth = spriteSheet.getSize().x / 2;
	spriteHeight = spriteSheet.getSize().y;

	for (int row = 0; row < 1; row++)
	{
		for (int col = 0; col < 2; col++)
		{
			sf::IntRect waspRect(col * spriteWidth, row * spriteHeight, spriteWidth, spriteHeight);
			waspFly.addFrame(waspRect);
		}
	}

	waspFly.setFrameSpeed(0.1);
	setTextureRect(waspFly.getCurrentFrame());

	// Set Initial Properties
	setSize(sf::Vector2f(50, 50));
	setVelocity(sf::Vector2f(-((rand() % 50) + 130), 0));
	_isAlive = true;
}

Wasp::~Wasp()
{

}

void Wasp::update(float dt)
{
	// Animate
	waspFly.animate(dt);
	setTextureRect(waspFly.getCurrentFrame());

	// Randomise Spawn Position
	if (!getPosition().x && !getPosition().y)
	{
		setPosition(sf::Vector2f((rand() % 300) + 1400, (rand() % (500)) + 200));
	}

	// Movement
	move(velocity * dt);
	setCollisionBox(sf::FloatRect(getPosition().x - 25, getPosition().y, getSize().x + 50, getSize().y));
}

bool Wasp::isAlive()
{
	return _isAlive;
}

void Wasp::kill()
{
	_isAlive = false;
}

void Wasp::spawn()
{
	_isAlive = true;
}