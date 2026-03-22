#pragma once

#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/Input.h"
#include "Framework/GameObject.h"
#include "Framework/AudioManager.h"
#include <string.h>
#include "Framework/Collision.h"
#include <iostream>

class Slasher : BaseLevel {
public:
	Slasher(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~Slasher();

	void handleInput(float dt) override;
	void update(float dt);
	void render();
	bool getWon();

	void restartGame();
	void resetPositions();
	void increaseDifficulty();

private:
	// Default functions for rendering to the screen.
	GameObject cursor;
	sf::Texture cursorTexture[2];

	sf::Text Click;
	sf::Font font;

	GameObject mouseIndicator;
	sf::Texture mouseIndicatorTexture[2];

	GameObject person;
	sf::Texture personTexture[5];

	GameObject background;
	sf::Texture backgroundTexture;

	AudioManager sound;

	int CLICKS_REQUIRED = 10;
	int currentClicks = 0;  // Renamed from ouchCount for clarity
    int damageState = 0;     // Tracks which damage texture to show
	

	bool getWin = false;
	bool played = false;

	// Default variables for level class.

};
