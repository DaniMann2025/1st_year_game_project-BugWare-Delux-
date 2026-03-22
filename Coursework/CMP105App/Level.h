#pragma once

#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/Collision.h"
#include "Menu.h"
#include "Lives.h"
#include <memory>


class MosquitorBoss;
class Spacebar;

class Level : public BaseLevel{
public:
	Level();

	Level(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud, Menu* menu);
	
	~Level();

	void SetSpacebar(Spacebar* s) { spacebarToUpdate = s; };
	void handleInput(float dt) override;
	void update(float dt);
	void render();
	//bool gameTimer(bool isWin);
	bool curtainCall(float dt);
	void loseLife(float dt);

	void setInstructionText(std::string text);
	void setControlText(std::string text);
	void setWonGame(bool newWon);
	bool getWonGame();
	void setCurtain(bool newCurtain);
	void setContinueCurtain(bool newCurtain);
	bool getContinueCurtain();
	void setLives(int newLives);
	int getLives();
	void setTimeUp(bool newTime);
	bool getTimeUp();
	bool getAntWalk();
	void setAntWalk(bool newAntWalk);
	void setAntDraw(bool newAntDraw);
	void setCurtainReset(bool newCurtainReset);
	void setGameOver(bool isGameOver);
	int getScore();
	void setLoad();
	void resetGameState(float dt);

	void setMosquitorBoss(MosquitorBoss* boss);
	bool difficultyIncreaseCall();
	
	int getTempScore() const { return tempScore; }
	void setTempScore(int newScore) { if (newScore >= 0) tempScore = newScore; }
	
	bool shouldIncreaseDifficulty(int currentScore) const {
		return (currentScore % 2 == 0) && (currentScore > tempScore);
	}

private:
	// Default functions for rendering to the screen.
	
	//main menu
	sf::Texture menuTextureBG;
	Bg menuBG;
	bool isMenu = true;

	bool continueCurtain = false;
	bool drawAnt = false;
	bool antWalk;
	bool timeUp = false;
	Spacebar* spacebarToUpdate;
	//Framework
	bool wonGame = false;
	bool gameOver = false;
	GameFrame utility{ false , true};
	GameFrame ant{true, false};
	GameFrame boxBack{ false , false};
	Bg load;
	sf::Texture loadScreen;
	bool loading = true;
	bool loadingDone = false;

	//firstLoop is a tempory variable that stops all the lives being lost immediatly once one minigame has been lost
	bool firstLoop;
	sf::Text livesText;
	int lives;
	Lives livesVisual[4];
	int score = -1;
	
	//Pointers
	Menu* menuRef;  // Store reference to menu
	MosquitorBoss* mosquitorBoss;

	// Default variables for level class.
	sf::Texture leafCurtainTexture;
	Bg leafCurtainR;
	Bg leafCurtainL;
	bool curtainReset = true;
	sf::Text instructionText;
	sf::Text controlText;
	sf::Font Pusab;
	bool soundPlayed = false;
	bool loseSound = false;
	AudioManager bgm;
	bool curtainCalled = false;
	bool isForwards;
	bool bossWin = false;
	bool skipCurtains = false;

	//Temporary score storage for difficulty increase calculation
	int tempScore = 0;

	//for testing
	int startingMinigame = 0; 
	bool hasStartedSequence = false;
};

