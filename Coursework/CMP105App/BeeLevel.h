#pragma once
#include "Framework/BaseLevel.h"
#include "Framework/Collision.h"
#include "Bg.h"
#include "Bee.h"
#include "Stinger.h"
#include "Wasp.h"

class BeeLevel : public BaseLevel
{
public:
	// Constructor & Deconstructor
	BeeLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
	~BeeLevel();

	// Methods
	bool isWin();
	void handleInput(float dt) override;
	void update(float dt) override;
	void render() override;
	void restartGame();
	void resetPositions();
	void increaseDifficulty();
	

private:
	// Objects
	std::vector<Wasp> wasps;
	int NUM_WASPS = 3;  // Number of wasps spawn


	AudioManager sfx;
	sf::Texture hiveBackground;
	sf::Texture stingerSprite;
	Bg background;
	Bee bee;
	std::vector <Stinger> stingers;
	sf::Texture waspTexture;

	//enemy attributes for wasps shown
	std::vector<sf::Vector2f> initialEnemyPos;

	// Properties
	bool _isWin;
	int _waspsKilled;
	sf::Vector2f PlayerPos = sf::Vector2f(350, 100);
};
