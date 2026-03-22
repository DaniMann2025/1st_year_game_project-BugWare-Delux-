#pragma once
#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/Input.h"
#include "Framework/GameObject.h"
#include <string>
#include <iostream>
#include "Bg.h"
#include "Framework/AudioManager.h"
#include "PlayerPaddle.h"
#include <vector> 

class bugPongLevel : public BaseLevel
{

public:

	bugPongLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~bugPongLevel();
	
	bool getWon();
	void resetPositions();

	void handleInput(float dt) override;
	void update(float dt) override;
	void render() override;

	//This is used to check the collision for the ball and the player paddle
	bool ballCheckBounce(const sf::CircleShape& ball, const GameObject& paddle, const GameObject& obstacle);

	
	void checkScreenBounds();
	void increaseDifficulty();

private:

	bool gameWin;

	sf::CircleShape ball;

	float BALL_VELOCITY = 700.f;
	sf::Vector2f ballDirection = sf::Vector2f(BALL_VELOCITY, BALL_VELOCITY); //Sets the ball velocity


	sf::Texture playerPadImage;
	sf::Texture enemyPadImage;
	sf::Texture bgTexture;
	sf::Texture ballTexture;
	sf::Texture ObstacleTexture;

	PlayerPaddle playerPad;

	GameObject Obstacle[3];

	// Background
	Bg bgView;

	sf::Clock resetTimer;       // Tracks time since reset
	bool isResetting = false;   // Whether the ball is waiting to reset
	const float resetDelay = 1.0f; // 1-second delay
};


