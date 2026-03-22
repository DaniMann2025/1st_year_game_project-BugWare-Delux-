#pragma once
#include "Framework/GameObject.h"
#include <iostream>

class Stinger : public GameObject
{
public:
	// Constructor & Deconstructor
	Stinger();
	~Stinger();

	// Methods
	void update(float dt);
	void init(sf::Vector2f (spawnPos), sf::Texture* stingerSprite);
	bool isAlive();
	void kill();

private:
	// Objects
	sf::Texture stingerSprite;

	// Variables
	bool _isAlive;
};

