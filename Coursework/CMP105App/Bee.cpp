#include "Bee.h"

Bee::Bee()
{
	// Load Sprite
	if (!beeSprite.loadFromFile("gfx/Bee.png"))
	{
		std::cout << "Error - Failed to load \"gfx/Bee.png\"" << std::endl;
	}

	setTexture(&beeSprite);

	// Set Initial Properties
	setSize(sf::Vector2f(100, 90));
	setPosition(sf::Vector2f(350, 100));
	setVelocity(sf::Vector2f(0, 0));
}

Bee::~Bee()
{

}

void Bee::setWindow(sf::RenderWindow* win)
{
	window = win;
}

void Bee::setInput(Input* in)
{
	input = in;
}

void Bee::handleInput(float dt)
{
	// Bee Movement
	// - Should only move vertically at a constant speed via [Up] & [Down]

	if (input->isKeyDown(sf::Keyboard::S) && !(input->isKeyDown(sf::Keyboard::W)))
	{
		setVelocity(sf::Vector2f(0, 600));

	}
	else if (input->isKeyDown(sf::Keyboard::W) && !(input->isKeyDown(sf::Keyboard::S)))
	{
		setVelocity(sf::Vector2f(0, -600));
	}
	else
	{
		setVelocity(sf::Vector2f(0, 0));
	}
}

void Bee::update(float dt)
{
	// Bee Movement
	// - Should restrict movement between [350, 100] & [350, 700]
	move(velocity * dt);

	if (getPosition().y < 100)
	{
		setPosition(sf::Vector2f(getPosition().x, 100));
	}
	else if (getPosition().y > 700)
	{
		setPosition(sf::Vector2f(getPosition().x, 700));
	}
}