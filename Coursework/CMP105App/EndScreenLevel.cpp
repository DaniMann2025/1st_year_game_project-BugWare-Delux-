#include "EndScreenLevel.h"
EndScreenLevel::EndScreenLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud) {
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	victoryScreen.loadFromFile("gfx/Victory.png");
	gameOverScreen.loadFromFile("gfx/GameOver.png");
	bg.setSize(sf::Vector2f(1200, 900));
	bg.setPosition(0, 0);
	bg.setWindow(window);

	font.loadFromFile("font/Emak-Light.ttf");
	score.Bold;
	score.setFont(font);
	score.setPosition(910, 410);
	score.setCharacterSize(85);

	lives.Bold;
	lives.setFont(font);
	lives.setPosition(910, 410);
	lives.setCharacterSize(85);
}

EndScreenLevel::EndScreenLevel() {

}

EndScreenLevel::~EndScreenLevel() {

}
void EndScreenLevel::setVictory(bool isWin) {
	victory = isWin;
}
void EndScreenLevel::setLives(int newLives) {
	gameLives = newLives;
}
void EndScreenLevel::setScore(int newScore) {
	gameScore = newScore;
}
void EndScreenLevel::update(float dt) {
	std::string livesString = std::to_string(gameLives);
	lives.setString(livesString);
	std::string scoreString = std::to_string(gameScore);
	score.setString(scoreString);
	if (victory) {
		if (firstLoop) {
			bg.setTexture(&victoryScreen);
			bgm.playMusicbyName("mainTheme");
			firstLoop = false;
		}
	}
	else {
		if (firstLoop) {
			bg.setTexture(&gameOverScreen);
			bgm.playMusicbyName("wind");
			firstLoop = false;
		}
	}
}
void EndScreenLevel::handleInput(float dt) {
	if (input->isKeyDown(sf::Keyboard::Enter)) {
		window->close();
	}
}
void EndScreenLevel::render() {
	beginDraw();
	window->draw(bg);
	if (victory) {
		window->draw(lives);
	}
	else {
		window->draw(score);
	}
	
	
}