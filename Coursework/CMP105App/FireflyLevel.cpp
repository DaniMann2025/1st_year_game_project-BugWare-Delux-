#include "FireflyLevel.h"
FireflyLevel::FireflyLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	bool won = false;

	//initialising fireflies
	for (int i = 0; i < 5; i++) {
		//first 5 fireflies in this list are the pattern to copy and cannot be interacted with by the player
		fireflies[i].randomiseOn();
	}

	//dealing with their position
	int xpos = 350;
	int ypos = 150;
	for (int i = 0; i < 10; i++) {
		fireflies[i].setInput(in);
		if (i == 5) {
			xpos = 350;
			ypos = 550;
		}
		else if (i == 3 || i == 8) {
			xpos = 450;
			ypos -= 100;
		}
		fireflies[i].setPosition(xpos, ypos);
		xpos += 190;
	}
}

FireflyLevel::~FireflyLevel(){}



void FireflyLevel::handleInput(float dt) {
	for (int i = 5; i < 10; i++) {
		fireflies[i].handleInput();
	}
}

void FireflyLevel::update(float dt) {
	for (int i = 0; i < 10; i++) {//animate the fireflies
		fireflies[i].updateAp(dt);
	}
	won = fireflies[0].checkWon(fireflies);
}

//end draw will be done by level.cpp render function
void FireflyLevel::render() {
	beginDraw();
	window->clear(sf::Color(175, 200, 92));
	for (int i = 0; i < 10; i++) {
		window->draw(fireflies[i]);
	}
}

bool FireflyLevel::getWon() {
	resetPositions();
	return won;
}


void FireflyLevel::resetPositions() {
	
	bool won = false;
	

	for (int i = 0; i < 5; i++) {
		//all fire flies are off first
		fireflies[i].off();
	}

	//initialising fireflies
	for (int i = 0; i < 5; i++) {
		//first 5 fireflies in this list are the pattern to copy and cannot be interacted with by the player
		fireflies[i].randomiseOn();
	}

	//dealing with their position
	int xpos = 350;
	int ypos = 150;
	for (int i = 0; i < 10; i++) {
		if (i == 5) {
			xpos = 350;
			ypos = 550;
		}
		else if (i == 3 || i == 8) {
			xpos = 450;
			ypos -= 100;
		}
		fireflies[i].setPosition(xpos, ypos);
		xpos += 190;
	}
}