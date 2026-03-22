#pragma once
#include "Framework/GameObject.h"
#include "GameFrame.h"
#include <iostream>

class Wasp : public GameObject
{
	sf::RectangleShape shape;
	sf::Texture* texture;

public:
	// Constructor & Deconstructor
	Wasp();
	~Wasp();

	// Methods
	void update(float dt);
	bool isAlive();
	void kill();
	void spawn();


private:
	// Objects
	sf::Texture spriteSheet;
	Animation waspFly;

	// Properties
	int spriteWidth;
	int spriteHeight;
	bool _isAlive;
};

