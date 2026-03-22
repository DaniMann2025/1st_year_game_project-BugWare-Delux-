#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"
#include <ctime>
class GameFrame :
	public GameObject
{
protected:
	bool isAnt;
	//bool won;//refers to the current microgame thats being played, not the overall 
	//temp until images to display lives are made
	sf::Text livesT;
	sf::Font font;
	
	sf::Texture texture;
	sf::Texture defaultFrame;
	Animation animation;

public:
	GameFrame(bool isAnt, bool isFront);
	GameFrame();
	~GameFrame();

	//shows the user how many lives the have. Will be images one day
	sf::Text printLives(int lives);

	bool collisionResponse(float dt);
	void animate(float dt);
	void reset(float dt);
};