#pragma once
#include "Framework/GameObject.h"
#include "Stinger.h"
#include <iostream>

class Bee : public GameObject
{
public:
	// Constructor & Deconstructor
	Bee();
	~Bee();

	// Methods
	void setWindow(sf::RenderWindow* win);
	void setInput(Input* in);
	void handleInput(float dt);
	void update(float dt) override;

private:
	// Objects
	sf::Texture beeSprite;
	std::vector<Stinger> stingers;
	sf::Vector2f PlayerPos;
	// Properties
	
};

