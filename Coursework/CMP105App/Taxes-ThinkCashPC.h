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
	private:
		bool taxesWin;
		sf::Texture capertillarTexture;
		sf::Texture letterTexture;
		sf::Texture TaxesTextureBG;

		Capertillar capertillar;
		TaxLetter letter[6];
		Bg TaxesBG;
};

