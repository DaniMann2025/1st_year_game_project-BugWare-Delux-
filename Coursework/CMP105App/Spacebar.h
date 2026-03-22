#pragma once

#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/Input.h"
#include "Framework/GameObject.h"
#include "Framework/Animation.h"
#include "Muncher.h"

class Spacebar : BaseLevel {
public:
	Spacebar(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~Spacebar();

	void handleInput(float dt) override;
	void update(float dt);
	void render();
	bool getWin();

	void restartGame();
	void increaseDifficulty();


	//Code to carry SPACE_PRESS for EndlessMode using Encapsulation
	


private:

	int SPACE_PRESS = 10; //Amount of times to press space to complete the game
	int Counter = 0;

	// Default functions for rendering to the screen.
	GameObject Background;
	sf::Texture BackgroundTexture;

	GameObject Leaves;
	GameObject Trunk;
	
	sf::Font font;
	sf::Text Text;

	sf::Texture MuncheringTexture;
	Muncher muncher;

	AudioManager sfx;

	int goobledPercent = 100;

	// Default variables for level class.

	bool win = false;

};
