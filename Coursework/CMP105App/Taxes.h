#pragma once
#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Bg.h"
#include "Capertillar.h"
#include "TaxLetter.h"
class Taxes :
    public BaseLevel
{
public:
	//public functions for Tax minigame
	Taxes(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	Taxes();
	~Taxes();

	void handleInput(float dt) override;
	void update(float dt);
	void render();
	bool getWin();

	//used to reset the microgame once played
	void resetPositions();
	void restartGame();
	void resetLetters();
	void increaseDifficulty();

	private:

		int NUM_LETTERS = 6; // number of letters
		float letterSpawnCooldown = 3.0f; // Cooldown in seconds
		float elapsedTime = 0.0f; // Time tracker

		bool taxesWin = true;
		sf::Texture capertillarTexture;
		sf::Texture capertillarDeadTexture;
		sf::Texture letterTexture;
		sf::Texture TaxesTextureBG;

		Capertillar capertillar;
		GameObject capertillarFake;

		std::vector<TaxLetter> letter;
	
		Bg TaxesBG;

		AudioManager sfx;
};

