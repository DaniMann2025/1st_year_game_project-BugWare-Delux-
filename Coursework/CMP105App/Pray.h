#pragma once


#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/Input.h"
#include "Framework/GameObject.h"
#include <string.h>
#include <iostream>
#include "Framework/AudioManager.h"

class Pray : BaseLevel {
public:
	Pray(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~Pray();

	void handleInput(float dt) override;
	void update(float dt);
	void render();
	bool getWon();
	void reset();

private:
	// Default functions for rendering to the screen.
	GameObject Keys[4];
	sf::Text Letters[4];
	sf::Font font;
	AudioManager sound;

	GameObject MantisBackground[2];
	sf::Texture MantisbgTexture[2];


	GameObject Mantis[2];
	sf::Texture MantisTexture[2];

	bool win = false;
	bool played = false;

	// Default variables for level class.


};