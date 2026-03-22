#include "GameFrame.h"
#include <ctime>
#include <iostream>

//lives set to 4 to begin with
GameFrame::GameFrame(bool isAntSet, bool isFront) {
	isAnt = isAntSet;
	if (isAnt) {
		texture.loadFromFile("gfx/antWalk.png");
		//defaultFrame.loadFromFile("gfx/antWalk.png", sf::IntRect(0, 0, 120, 90));
		setSize(sf::Vector2f(100, 70));
		setTexture(&texture);
		for (int i = 0; i < 360; i += 120) {
			animation.addFrame(sf::IntRect(i, 0, 120,90));
		}
		animation.setFrameSpeed(4.f/10.f);
	}
	else {
		if (isFront) {
			texture.loadFromFile("gfx/boxFront.png");
			//defaultFrame.loadFromFile("gfx/boxFront.png", sf::IntRect(0, 0, 120, 90));
		}
		else {
			texture.loadFromFile("gfx/boxBack.png");
			//defaultFrame.loadFromFile("gfx/boxBack.png", sf::IntRect(0, 0, 120, 90));
		}
		setSize(sf::Vector2f(160, 130));
		setTexture(&texture);
		for (int i = 0; i < 600; i += 120) {
			animation.addFrame(sf::IntRect(i, 0, 120, 90));
		}
		animation.setFrameSpeed(1.f/10.f);
	}
	texture.setSmooth(true);
	setTextureRect(animation.getCurrentFrame());
};

GameFrame::GameFrame() {};
GameFrame::~GameFrame() {};

sf::Text GameFrame::printLives(int lives) {
	std::string livesString = std::to_string(lives);
	std::string message = "Lives left: " + livesString;
	if (!font.loadFromFile("font/arial.ttf")) {
		std::cout << "error loading font\n";
	}
	livesT.setFont(font);
	livesT.setString(message);
	livesT.setCharacterSize(32);
	livesT.setFillColor(sf::Color::Red);
	livesT.setPosition(10, 10);
	return livesT;
}

bool GameFrame::collisionResponse(float dt) {
	setPosition(1070, 830);
	return true;
}

void GameFrame::animate(float dt){
	animation.animate(dt);
	setTextureRect(animation.getCurrentFrame());
}

void GameFrame::reset(float dt) {
	animation.reset();
	animation.animate(dt);
	setTextureRect(animation.getCurrentFrame());
}