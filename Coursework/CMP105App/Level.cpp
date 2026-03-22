#include "Level.h"
#include <cstdlib>//library for rand()
#include <ctime>
#include "MosquitorBoss.h"

Level::Level() {}
Level::Level(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud, Menu* menu) 
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;
	menuRef = menu;


	// initialise game objects
	wonGame = false;
	continueCurtain = false;
	isForwards = true;

	//ant and box objects (box is 2 objects, front and back)
	//utility also functions as the front part of the box that displays the timer, to avoid having to create another object when one isn't needed
	utility.setPosition(10, 770);
	utility.setCollisionBox(sf::FloatRect(30, 0, 1, 90));

	boxBack.setPosition(10, 770);
	boxBack.setCollisionBox(sf::FloatRect(0, 0, 140, 90));

	ant.setPosition(1070, 830);
	ant.setCollisionBox(sf::FloatRect(10, 0, 100, 90));

	leafCurtainTexture.loadFromFile("gfx/leafCurtainR.png");
	leafCurtainR.setTexture(&leafCurtainTexture);
	leafCurtainR.setSize(sf::Vector2f(1200, 900));
	leafCurtainR.setPosition(1200, 0);
	leafCurtainR.setWindow(window);
	leafCurtainR.setInput(input);

	leafCurtainL.setTexture(&leafCurtainTexture);
	leafCurtainL.setSize(sf::Vector2f(1200, 900));
	leafCurtainL.setPosition(0, 0);
	leafCurtainL.setScale(sf::Vector2f(-1.0f, 1.0f));//flips image
	leafCurtainL.setWindow(window);
	leafCurtainL.setInput(input);

	loadScreen.loadFromFile("gfx/load.png");
	load.setTexture(&loadScreen);
	load.setSize(sf::Vector2f(1200, 900));

	// Load Font
	Pusab.loadFromFile("font/pusab.otf");

	// Instruction Text Intial Properties
	instructionText.setFont(Pusab);
	instructionText.setString("Error");
	instructionText.setCharacterSize(128);
	instructionText.setPosition(400, -200);
	instructionText.setOutlineColor(sf::Color(0,0,0,255));//it didn't want me to type black
	instructionText.setOutlineThickness(4);
	instructionText.setFillColor(sf::Color(255,255,255,255));

	// Control Text Initial Properties
	controlText.setFont(Pusab);
	controlText.setString("Error");
	controlText.setCharacterSize(48);
	controlText.setPosition(400, 1400);
	controlText.setOutlineColor(sf::Color::Black);//it didn't want me to type black
	controlText.setOutlineThickness(4);
	controlText.setFillColor(sf::Color::White);

	

	lives = 4;
	livesText = utility.printLives(lives);
	firstLoop = true;

	int x = 10;
	for (int i = 0; i < 4; i++) {
		livesVisual[i].setPosition(x, 10);
		x += 90;
	}
}

Level::~Level() {}

bool Level::getWonGame() {
	return wonGame;
}

bool Level::getContinueCurtain() {
	return continueCurtain;
}

void Level::setWonGame(bool newWon) {
	wonGame = newWon;
}

void Level::setContinueCurtain(bool newCurtain) {
	continueCurtain = newCurtain;
}

void Level::setInstructionText(std::string text) {
	instructionText.setString(text);
	instructionText.setPosition(600 - ((text.size() * 65) / 2), instructionText.getPosition().y);
}

void Level::setControlText(std::string Text)
{
	controlText.setString(Text);
	std::string text = controlText.getString();
	controlText.setPosition(600 - ((text.size() * 24) / 2), controlText.getPosition().y);
}

void Level::setLives(int newLives) {
	lives = newLives;
}

int Level::getLives() {
	return lives;
}

void Level::loseLife(float dt) {
	loseSound = true;
	if (lives - 1 >= 0) {
		lives -= 1;
		livesVisual[lives].updateLives(lives, dt);
	}
}

void Level::setTimeUp(bool newTime) {
	timeUp = newTime;
}

bool Level::getTimeUp() {
	return timeUp;
}

bool Level::getAntWalk() {
	return antWalk;
}
void Level::setCurtainReset(bool newCurtainReset) {
	curtainReset = newCurtainReset;
}
void Level::setAntDraw(bool newAntDraw) {
	drawAnt = newAntDraw;
}
void Level::setAntWalk(bool newAntWalk) {
	antWalk = newAntWalk;
}


int Level::getScore() {
	return score;
}


//reset
void Level::resetGameState(float dt) {
	utility.reset(dt);
	lives = 4;
	score = 0;
	ant.setPosition(1070, 830);
	wonGame = false;
	setContinueCurtain(false);
	setAntWalk(false);
	firstLoop = true;
	timeUp = false;

	if (mosquitorBoss) {
		mosquitorBoss->resetPositions();
		curtainCalled = false;
		continueCurtain = false;
	}

	// Reset curtain positions
	leafCurtainL.setPosition(1200, 0);
	leafCurtainR.setPosition(1200, 0);
}

void Level::setCurtain(bool newCurtain) {
	curtainReset = newCurtain;
}
void Level::setGameOver(bool isGameOver) {
	gameOver = isGameOver;
}
// handle user input
void Level::handleInput(float dt) {
	
}

void Level::setMosquitorBoss(MosquitorBoss* boss) {
	mosquitorBoss = boss;
}



// Update game objects
void Level::update(float dt)
{
	//std::cout << "[DEBUG] Lives: " << lives << std::endl;

	
	if (antWalk && !(menuRef->getMinigame() == 14)) {
		ant.animate(dt);
		ant.setPosition(ant.getPosition().x - (216 * dt), ant.getPosition().y);
		if (Collision::checkBoundingBox(&ant, &boxBack)) {
			utility.animate(dt);
			boxBack.animate(dt);
			if (Collision::checkBoundingBox(&ant, &utility)) {
				timeUp = ant.collisionResponse(dt);
				utility.reset(dt);
				boxBack.reset(dt);
			}
		}
		else {
		timeUp = false;
		}	


	}
	//IMPORTANT FOR BOSS
	
	//This is for microgame 14 for boss
	
	if (menuRef->getMinigame() == 14 && mosquitorBoss) {
		mosquitorBoss->update(dt);

		//Only check for win condition if not already won
		if (!mosquitorBoss->getWon()) {

			//If player loses, keep them in the same microgame
			if (timeUp && !mosquitorBoss->getWon() && !curtainReset) {
				if (firstLoop) {
					
					firstLoop = false;  // Prevent multiple life losses
					if (lives > 0) {
						mosquitorBoss->resetPositions();
						timeUp = false;
					}
					else {
						gameOver = true;
					}
				}
			}

		}
		else {
			// Player has won the boss fight
			if (!curtainCalled) {
				curtainCall(dt);
				curtainCalled = true;
			}
		}
	}
	
	
}


void Level::setLoad() {
	loading = false;
}




bool Level::curtainCall(float dt) {//Summons the leaf curtains

	if (!menuRef) return false;

	//std::cout << "called\n";
	antWalk = false;
	static bool isForwards = true;
	static sf::Clock curtainDelay;  //delay before opening the curtains
	static int textPos = window->getSize().y;
	//std::cout << curtainDelay.getElapsedTime().asSeconds() << std::endl;


if (curtainReset) { return false; }//only continue if the class variable says it's allowed
	if (leafCurtainL.getPosition().x < 1200 && isForwards) {
		//std::cout << "leafCurtainL.getPosition().x < 1200 && isForwards\n";
		leafCurtainL.curtainL(dt);
		leafCurtainR.curtainR(dt);
		curtainDelay.restart();
		if (!soundPlayed) {
			bgm.playSoundbyName("leaves");
			soundPlayed = true;
		}
	}
	else {
		if (isForwards) {
			//std::cout << "isForwads\n";

			//When enter has been pressed
			//menu->setMinigame(menu->getMinigame() + 1);// setting minigame formula


			//Check when endless is on
			if (!menuRef->EndlessModeOn()) { // when it's off
				if (!hasStartedSequence) {
					menuRef->setMinigame(startingMinigame); //you can put in a number up to 14 to start  on a certain minigame
					hasStartedSequence = true; //sequence check flag
				}
				else {
					menuRef->setMinigame(menuRef->getMinigame() + 1);
				}
			}
			else if (menuRef->EndlessModeOn()) { //When it's on
				menuRef->setMinigame(rand() % 15); // Random microgame in endless mode
				//menuRef->setMinigame(13);
			}
			
			if (menuRef->getMinigame() == 14) {
				curtainCalled = false;
			}

			int tempScore = 0;


			drawAnt = true;
			continueCurtain = true;
			leafCurtainR.setPosition(0, 0);
			isForwards = false;
			timeUp = false;
			firstLoop = false;
			bgm.stopAllMusic();

			if (loseSound && !(menuRef->getMinigame() == 14 ) )
			{
				bgm.playMusicbyName("loseJingle");
			}
			else if (!loseSound) {
				score += 1;

				bgm.playMusicbyName("victoryJingle");
				soundPlayed = false;
			}
			loseSound = false;
			if (gameOver == true) {
				menuRef->setMinigame(-2);
			}
		}
		isForwards = false;
		if (curtainDelay.getElapsedTime().asSeconds() >= 2.0f) {
			//std::cout << "curtainDelay.getElapsedTime().asSeconds() >= 2.0f\n";
			if (!soundPlayed) {
				bgm.playSoundbyName("leaves");
				soundPlayed = true;
			}
			if (leafCurtainL.getPosition().x > 0) {
				leafCurtainL.curtainR(dt);
				leafCurtainR.curtainL(dt);
				if (instructionText.getPosition().y > -200) {
					instructionText.move(0, -400 * dt);
				}

				if (controlText.getPosition().y < 1400)
				{
					controlText.move(0, 1000 * dt);
				}
			}
			else {
				continueCurtain = false;
				isForwards = true;
				curtainReset = true;
				antWalk = true;
				soundPlayed = false;
				//utility.updateSeconds();//reset the timer once the curtains open up
				if (!gameOver && menuRef->getMinigame() != 14) {
					bgm.playMusicbyName("levelTheme");
				}
				else if(menuRef->getMinigame() == 14) {
					//boss music
					bgm.playMusicbyName("bossMusic");
				}
				return true;
			}
		}
		else if (instructionText.getPosition().y < 200) {
			instructionText.move(0, 400 * dt);
			controlText.move(0, -1000 * dt);
		}
		//}

	}



	//std::cout << leafCurtainR.getVelocity().x << std::endl;
	//std::cout << dt << std::endl;
	return false;
}

//setter
bool Level::difficultyIncreaseCall() {
	return true;
}

// Render level
//no begin draw because draw will have been begun by the microgame being played, and would erase whatever it's rendering
void Level::render() {

	//beginDraw();
	if (loading == true) {
		beginDraw();
		window->draw(load);
		endDraw();
		//std::cerr << "We loadin" << std::endl;
		return;

	}
	
	else {
		if (drawAnt) {
			for (int i = 0; i < 4; i++) {
				window->draw(livesVisual[i]);
			}
			window->draw(boxBack);
			window->draw(ant);
			window->draw(utility);
		}

		window->draw(leafCurtainR);
		window->draw(leafCurtainL);
		window->draw(instructionText);
		window->draw(controlText);
	}
	endDraw();

	
}

