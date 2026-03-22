#include "Spider.h"

void Spider::setInput(Input* in) {
	input = in;
}

Spider::Spider(int numFlies)
{

	velocity = sf::Vector2f(0, 0);

	if (numFlies <= 0) {
		numFlies = 1;
	}

	numberFlies = numFlies;

	// Load Sprite Sheet
	if (!spriteSheet.loadFromFile("gfx/spiderSpriteSheet.png"))
	{
		std::cout << "Error - Failed to load \"gfx/spiderSpriteSheet.png\"" << std::endl;
	}

	setTexture(&spriteSheet);



	// Calculate Animations
	const int Max_Cols = 2;
	const int Max_Rows = 4;

	spriteWidth = spriteSheet.getSize().x / Max_Cols;
	spriteHeight = spriteSheet.getSize().y / Max_Rows;

	spiderStill.addFrame(sf::IntRect(0, 0, spriteWidth, spriteHeight));



	for (int row = 0; row < std::min(numberFlies, Max_Rows); row++)
	{
		for (int col = 0; col < std::min(numberFlies, Max_Cols); col++)
		{
			sf::IntRect spiderRect(col * spriteWidth, row * spriteHeight, spriteWidth, spriteHeight);
			
			switch (row)
			{
			case 0:
				if (col == 0) { spiderUp.setFrameSpeed(0.1); }
				spiderUp.addFrame(spiderRect); break;
			case 1:
				if (col == 0) { spiderRight.setFrameSpeed(0.1); }
				spiderRight.addFrame(spiderRect); break;
			case 2:
				if (col == 0) { spiderDown.setFrameSpeed(0.1); }
				spiderDown.addFrame(spiderRect); break;
			case 3:
				if (col == 0) { spiderLeft.setFrameSpeed(0.1); }
				spiderLeft.addFrame(spiderRect); break;
			}
		}
	}

	currentAnimation = &spiderStill;
	setTextureRect(currentAnimation->getCurrentFrame());

	size.resize(numberFlies);
	speed.resize(numberFlies);


	// Fill out size & speed vectors
	for (int i = 0; i < Spider::numberFlies; i++)
	{
		size[i] = 50 + (25 * i);
		speed[i] = 300 + (150 * i);
	}

	// Set Initial Properties
	setPosition(sf::Vector2f(417, 300)); // Centre of the web.
	setSize(sf::Vector2f(size[0], size[0]));
	_fliesEaten = 0;
}

Spider::~Spider()
{
	// Deconstructor
}

void Spider::setWindow(sf::RenderWindow* wnd)
{
	// Set Window
	window = wnd;
}

void Spider::handleInput(float dt)
{
	// Spider Controls
	if (input->isPressed(sf::Keyboard::D))
	{
		setVelocity(speed[_fliesEaten], 0);
		currentAnimation = &spiderRight;
		currentAnimation->reset();
	}
	else if (input->isPressed(sf::Keyboard::S))
	{
		setVelocity(0, speed[_fliesEaten]);
		currentAnimation = &spiderDown;
		currentAnimation->reset();
	}
	else if (input->isPressed(sf::Keyboard::W))
	{
		setVelocity(0, -speed[_fliesEaten]);
		currentAnimation = &spiderUp;
		currentAnimation->reset();
	}
	else if (input->isPressed(sf::Keyboard::A))
	{
		setVelocity(-speed[_fliesEaten], 0);
		currentAnimation = &spiderLeft;
		currentAnimation->reset();
	}
}

void Spider::update(float dt)
{
	// Animate
	currentAnimation->animate(dt);
	setTextureRect(currentAnimation->getCurrentFrame());

	// Spider Movement - Window border portals to opposite side.
	move(velocity * dt);

	if (getPosition().x > window->getSize().x)
	{
		setPosition(0 - spriteWidth, getPosition().y);
	}
	else if (getPosition().x < 0 - spriteWidth)
	{
		setPosition(window->getSize().x, getPosition().y);
	}
	else if (getPosition().y > window->getSize().y)
	{
		setPosition(getPosition().x, 0 - spriteHeight);
	}
	else if (getPosition().y < 0 - spriteHeight)
	{
		setPosition(getPosition().x, window->getSize().y);
	}

	// Collision Box
	setCollisionBox(sf::FloatRect(getPosition().x, getPosition().y, getSize().x, getSize().y));
}



void Spider::ateFly()
{


	// Check if we can eat another fly without going out of bounds
	if (_fliesEaten >= size.size() - 1) return;

	_fliesEaten++; //Increment  

	// Update spider size
	setSize(sf::Vector2f(size[_fliesEaten], size[_fliesEaten]));

	// Ensure texture rect matches new size
	setTextureRect(currentAnimation->getCurrentFrame());


	// Update velocity based on current direction
	if (getVelocity().x != 0)
	{
		if (getVelocity().x > 0)
		{
			setVelocity(sf::Vector2f(speed[_fliesEaten], 0));
		}
		else
		{
			setVelocity(sf::Vector2f(-speed[_fliesEaten], 0));
		}
	}
	else
	{
		if (getVelocity().y > 0)
		{
			setVelocity(sf::Vector2f(0, speed[_fliesEaten]));
		}
		else
		{
			setVelocity(sf::Vector2f(0, -speed[_fliesEaten]));
		}
	}

}

int Spider::getAte()
{
	// Return how many flies have been consumed
	return _fliesEaten;
}

void Spider::resetAte() {
	_fliesEaten = 0;
	setSize(sf::Vector2f(size[0], size[0])); // Reset to initial size
}