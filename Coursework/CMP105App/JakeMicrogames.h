#pragma once

#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/AudioManager.h"
#include "Bg.h"

class JakeMicrogames : 
	public BaseLevel{
public:
	JakeMicrogames(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	JakeMicrogames();
	~JakeMicrogames();

	void handleInput(float dt) override;
	void update(float dt);
	void render();
	bool getWin();

private:
	// Default functions for rendering to the screen.
	sf::RectangleShape Board;
	sf::RectangleShape Outline;
	sf::RectangleShape Stand;
	sf::Font font;
	sf::Text text;
	AudioManager sound;

	sf::Texture BackgroundBug;
	Bg Bugground;
	// Default variables for level class.
	
	bool win = false;
	bool isPlayedOn = false;
	bool isPlayedOff = false;
};
