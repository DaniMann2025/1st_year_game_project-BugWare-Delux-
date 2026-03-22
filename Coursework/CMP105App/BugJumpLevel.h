#pragma once

#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/Input.h"
#include <string>
#include <iostream>
#include "BugJumpPlayer.h"
#include "Framework/GameObject.h"
#include "Framework/Collision.h"
//#include "DJbackground.h"
#include "BugJumpEnemy.h"
#include "Bg.h"

class BugJumpLevel : public BaseLevel {
public:
	BugJumpLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~BugJumpLevel();

	void restartGame();
	void resetPositions();

	void handleInput(float dt) override;
	void update(float dt) override;
	void render() override;
	bool getWin();


private:
	// Default variables for level class.

	bool win;

	//Textures
	sf::Texture PlayerTexture, skyRender, GroundRender, beejazz, hopper;

	//Measuring actual time


	BugJumpPlayer Playershow;



	GameObject Ground;
	beeClass BeeMovieBee;
	grasshopperClass GrassHoppa;

	sf::FloatRect collisionBox;

	Bg view;

};

