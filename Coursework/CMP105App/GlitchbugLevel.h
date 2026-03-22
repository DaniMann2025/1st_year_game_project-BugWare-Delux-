#pragma once
#include "Framework/BaseLevel.h"
#include "Glitchbug.h"
#include "Cursor.h"
#include "Bg.h"

class GlitchbugLevel :
    public BaseLevel
{

public:
	
	
	GlitchbugLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~GlitchbugLevel();
	void handleInput(float dt) override;
	void update(float dt);
	void render();

	void resetPositions();
	void restartGame();

	bool getWon();
	void increaseDifficulty();

private:
	sf::Texture debugTextureBG;
	Bg DebugBG;
	sf::Texture glitchbugTexture;

	int NUM_BUGS = 4; // the number of bugs shown in the microgame
	std::vector<Glitchbug> glitchbug;
	
	sf::Texture debugTextureCursor1;
	sf::Texture debugTextureCursor2;
	Cursor cursor;
	Input cursorIn;
	sf::Font Pusab;
	sf::Text instructionText;
	bool debugWin;
	AudioManager sfx;
	int glitchbugsLeft;
};