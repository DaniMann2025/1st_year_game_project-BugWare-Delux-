#include "GlitchbugLevel.h"

GlitchbugLevel::GlitchbugLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud){
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	

	glitchbugsLeft = NUM_BUGS;

	debugWin = false;

	debugTextureBG.loadFromFile("gfx/DebugBG.png");
	DebugBG.setTexture(&debugTextureBG);
	DebugBG.setSize(sf::Vector2f(1200, 900));
	DebugBG.setPosition(0, 0);
	DebugBG.setWindow(window);
	DebugBG.setInput(input);

	debugTextureCursor1.loadFromFile("gfx/debugCursor1.png");
	debugTextureCursor2.loadFromFile("gfx/debugCursor2.png");
	cursor.setTexture(&debugTextureCursor1);
	cursor.setSize(sf::Vector2f(30, 30));
	cursor.setPosition(0, 0);
	cursor.setVelocity(0, 0);
	cursor.setWindow(window);

	glitchbugTexture.loadFromFile("gfx/GlitchbugSS.png");

	glitchbug.resize(NUM_BUGS);

	for (int i = 0; i < NUM_BUGS; i++) {
		glitchbug[i].setTexture(&glitchbugTexture);
		glitchbug[i].setSize(sf::Vector2f(55, 55));
		glitchbug[i].setVelocity(200, 200);
		glitchbug[i].setWindow(window);
		glitchbug[i].dead = false;
	}
	srand(time(0));

	for (int j = 0; j < NUM_BUGS; j++) {
		glitchbug[j].setPosition(94 + rand() % (1050 - 94), 90 + rand() % (750 - 90));//sets glitchbug to a random position from 94 to 1050
	}

	
}

GlitchbugLevel::~GlitchbugLevel() {}

void GlitchbugLevel::handleInput(float dt){}

void GlitchbugLevel::update(float dt) {

	instructionText.setString("Debug!");
	instructionText.setCharacterSize(128);
	instructionText.setPosition(400, instructionText.getPosition().y);
	int mouseX = input->getMouseX();
	int mouseY = input->getMouseY();
	cursor.setPosition(mouseX, mouseY);
	if (input->isLeftMousePressed()) {
		sfx.playSoundbyName("laser");
		for (int i = 0; i < NUM_BUGS; i++) {
			if ((mouseX + 15 > glitchbug[i].glitchbugX && mouseX + 15 < glitchbug[i].glitchbugX + 55) && mouseY + 15 > glitchbug[i].glitchbugY && mouseY + 15 < glitchbug[i].glitchbugY + 55) {
				glitchbug[i].dead = true;
			}
		}
	}
	if (input->isLeftMouseDown()) {
		cursor.setTexture(&debugTextureCursor2);
	}
	else {
		cursor.setTexture(&debugTextureCursor1);
	}
	for (int i = 0; i < NUM_BUGS; i++) {
		glitchbug[i].Scuttle(dt);
	}
	int glitchbugsLeft = NUM_BUGS;//initialised each frame
	for (int i = 0; i < NUM_BUGS; i++) {
		if (glitchbug[i].dead) { glitchbugsLeft -= 1; }
	}
	if (glitchbugsLeft == 0) { debugWin = true; }
	//gameTimer(debugWin);

	debugWin = (glitchbugsLeft == 0); //check when game wins when all bugs are dead
}

void GlitchbugLevel::render() {
	beginDraw();
	window->setMouseCursorVisible(false);
	window->draw(DebugBG);
	for (int i = 0; i < NUM_BUGS; i++) {
		if (!glitchbug[i].dead) { window->draw(glitchbug[i]); }
	}
	window->draw(cursor);
	//window->draw(livesText);
	//endDraw();
}

bool GlitchbugLevel::getWon() {
	if (debugWin) {
		restartGame();
		return true;
	}
	else {
		resetPositions();
		return false;
	}
	
}


void GlitchbugLevel::restartGame() {
	resetPositions();
	debugWin = true;
}

void GlitchbugLevel::resetPositions() {
	glitchbugsLeft = NUM_BUGS;
	debugWin = false;

	for (int i = 0; i < NUM_BUGS; i++) {
		glitchbug[i].dead = false;
		glitchbug[i].setPosition(94 + rand() % (1050 - 94), 90 + rand() % (750 - 90));//sets glitchbug to a random position from 94 to 1050
	}
} 

void GlitchbugLevel::increaseDifficulty() {
	NUM_BUGS++;

	glitchbug.resize(NUM_BUGS);

	// Resize all vectors to match the new NUM_SPIDERS
	for (int i = 0; i < NUM_BUGS; i++) {
		// Only initialize if this is a new bug (not previously initialized)
		if (glitchbug[i].getTexture() == nullptr) {
			glitchbug[i].setTexture(&glitchbugTexture);
			glitchbug[i].setSize(sf::Vector2f(55, 55));
			glitchbug[i].setVelocity(200, 200);
			glitchbug[i].setWindow(window);
		}
		glitchbug[i].dead = false;
		glitchbug[i].setPosition(94 + rand() % (1050 - 94), 90 + rand() % (750 - 90));
	}

}