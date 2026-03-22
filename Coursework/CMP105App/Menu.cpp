#include "Menu.h"
#include <iostream>

Menu::Menu(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud) {
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	minigameSelector = -1;
	lives = 4;
	firstLoop = true;
	callCurtain = false;

	menuTextureBG.loadFromFile("gfx/titleScreen.png");
	menuBG.setTexture(&menuTextureBG);
	menuBG.setSize(sf::Vector2f(1200, 900));
	menuBG.setPosition(0, 0);
	menuBG.setWindow(window);
	menuBG.setInput(input);
	bgm.playMusicbyName("mainTheme");
}

Menu::~Menu() {}



void Menu::handleInput(float dt) {
	if (input->isKeyDown(sf::Keyboard::Enter)) { //Start normal sequence mode
		bgm.stopAllMusic();
		callCurtain = true;
		endlessMode = false;
	}

	if (input->isKeyDown(sf::Keyboard::Backspace)) { //Endless mode
	
		audio->playSoundbyName("bossSpawn");
		bgm.stopAllMusic();
		callCurtain = true;
		endlessMode = true;
	}

	if (input->isKeyDown(sf::Keyboard::Escape)) { //Close game
		window->close();
	}

}

void Menu::update(float dt){
	
}


void Menu::render() {
	beginDraw();
	window->draw(menuBG);
}

int Menu::getMinigame() {
	return minigameSelector;
}

void Menu::setMinigame(int newMinigame) {
	minigameSelector = newMinigame;
}

bool Menu::getCurtain() {
	return callCurtain;
}

void Menu::setCurtain(bool newCurtain) {
	callCurtain = newCurtain;
}



//Endless implementation
bool Menu::EndlessModeOn() const {
	return endlessMode;
}

void Menu::setEndlessMode(bool mode) {
	endlessMode = mode;
}

bool Menu::getEndlessMode() const {
	return endlessMode;
}

void Menu::setBossDefeated(bool defeated) {
	bossDefeated = defeated;
}

bool Menu::isBossDefeated() const {
	return bossDefeated && minigame == 14;
}