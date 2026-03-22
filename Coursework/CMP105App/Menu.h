#pragma once
#include "Framework/BaseLevel.h"
#include <SFML/Graphics.hpp>
#include "GameFrame.h"
#include "Bg.h"

class Level;

class Menu :
    public BaseLevel
{
public:
	Menu(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~Menu();

	void handleInput(float dt) override;
	void update(float dt);
	void render();

	void setMinigame(int newMinigame);
	int getMinigame();
	bool getCurtain();
	void setCurtain(bool newCurtain);

	//My additions DJ
	bool EndlessModeOn() const;
	void setEndlessMode(bool mode);
	bool getEndlessMode() const;

	void setBossDefeated(bool defeated); 
	bool isBossDefeated() const; 

private:
	sf::Texture menuTextureBG;
	Bg menuBG;
	GameFrame gameframe;

	int minigameSelector;
	int lives;
	bool firstLoop;
	bool callCurtain;
	bool endlessMode = false;
	AudioManager bgm;

	bool bossDefeated;
	int minigame;
};