#pragma once
#include "Framework/GameObject.h"
#include <iostream>

class Fly : public GameObject
{
public:
	// Constructor & Deconstructor
	Fly();
	~Fly();

	//Functions
	void setWindow(sf::RenderWindow* wnd);
	void update(float dt) override;
	bool isAlive();
	void kill();

	//to make it respawn
	void revive();

	bool isInitialized() const { return initialized; }

private:

	// Variables
	bool _isAlive;
	sf::Vector2f spawnPos;
	bool initialized = false;
	

	// Objects
	sf::Texture flySprite;
	sf::RenderWindow* window;
	static sf::Texture flyTexture;  // Make texture static so all flies share it
};