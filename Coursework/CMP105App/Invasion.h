#pragma once
using namespace std;

#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/Input.h"
#include "Framework/GameObject.h"
#include <string.h>
#include "Framework/AudioManager.h"
#include "Framework/Collision.h"
#include <iostream>

class Invasion : BaseLevel {
public:
	Invasion(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~Invasion();

	void handleInput(float dt) override;
	void update(float dt);
	void render();
	bool getWon();
	void reset();
	void countrySelect();

private:
	// Default functions for rendering to the screen.

	GameObject cursor[2];
	sf::Texture cursorTexture[2];

	GameObject background;
	sf::Texture backgroundTexture;

	GameObject win;
	sf::Texture winTexture;

	sf::Text DisplayCountry;
	sf::Font font;

	GameObject flag;
	sf::Texture flagTexture;

	GameObject testBox;
	GameObject hitBox[7];

	AudioManager sound;
	bool played = false;

	int mouseX;
	int mouseY;
	bool Won = false;
	bool lose = false;
	int countryToInvade = -1;
	string TextCountry = " ";
	AudioManager sfx;
	sf::RectangleShape debugHitbox;


	// Default variables for level class.

};
