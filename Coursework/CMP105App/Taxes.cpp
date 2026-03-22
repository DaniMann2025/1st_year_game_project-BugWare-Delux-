#include "Taxes.h"
Taxes::Taxes() {}
Taxes::Taxes(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud) {
window = hwnd;
input = in;
gameState = gs;
audio = aud;

letter.resize(NUM_LETTERS);

TaxesTextureBG.loadFromFile("gfx/taxesBG.png");
TaxesBG.setTexture(&TaxesTextureBG);
TaxesBG.setSize(sf::Vector2f(1200, 900));
TaxesBG.setPosition(0, 0);
TaxesBG.setVelocity(0, 0);
TaxesBG.setWindow(window);

capertillarTexture.loadFromFile("gfx/capertillar.png");
capertillarDeadTexture.loadFromFile("gfx/capertillarDead.png");
capertillar.setTexture(&capertillarTexture);
capertillar.setSize(sf::Vector2f(190, 90));
capertillar.setPosition(600, 660);
capertillar.setVelocity(0, 0);
capertillar.setWindow(window);

letterTexture.loadFromFile("gfx/irs.png");

srand(time(0));
int offset = 250;
for (int i = 0; i < NUM_LETTERS; i++) {
	letter[i].setTexture(&letterTexture);
	letter[i].setSize(sf::Vector2f(136, 153));
	letter[i].setVelocity(0, 400);
	letter[i].setWindow(window);
	letter[i].dead = false;
	letter[i].setPosition(rand() % 1100, (offset - 1500));
	offset -= 290;
	//std::cerr << letter[i].dead << std::endl;
}

}
Taxes::~Taxes() {}

void Taxes::handleInput(float dt) {
	static bool fixCapertillar = false;//allows the capertillar to move just once to set its animation
	if (taxesWin) {//if the player hasn't lost
		if (input->isKeyDown(sf::Keyboard::A) && capertillar.getPosition().x > 0 || fixCapertillar == false) {
			fixCapertillar = true;
			capertillar.slideL(dt);
			capertillar.move(capertillar.getVelocity() * dt);
		}
		else if (input->isKeyDown(sf::Keyboard::D) && capertillar.getPosition().x < 1010) {
			capertillar.slideR(dt);
			capertillar.move(capertillar.getVelocity() * dt);
		}
	}
}

void Taxes::update(float dt) {

	elapsedTime += dt; // Track elapsed time

	if (elapsedTime >= letterSpawnCooldown) {
		// Spawn a new letter
		int index = rand() % NUM_LETTERS; // Pick a random letter
		letter[index].setPosition(rand() % 1100, -100); // Spawn above screen
		letter[index].dead = false;

		elapsedTime = 0.0f; // Reset cooldown timer
	}

	for (int i = 0; i < NUM_LETTERS; i++) {
		letter[i].move(letter[i].getVelocity() * dt);
		letter[i].fall(dt);
		//std::cerr << letter[i].getPosition().y << std::endl;
		if (taxesWin == true) {//only check collision while the capertillar is alive
			if (capertillar.getPosition().x + 30 >  (letter[i].getPosition().x + 136)) {//if the capertillar's left edge is further right than the letter's right edge, they aren't colliding

			}
			else if (capertillar.getPosition().x + 80 < (letter[i].getPosition().x)) {//if the capertillar's right edge is further left than the letter's left edge, they aren't colliding

			}
			else if (capertillar.getPosition().y + 10 > (letter[i].getPosition().y + 153)) {//if the capertillar's top edge is lower than the letter's bottom edge, they aren't colliding

			}
			else if (capertillar.getPosition().y + 45 < (letter[i].getPosition().y + 75)) {//if the capertillar's bottom edge is higher than the letter's top edge, they aren't colliding

			}
			else {//if none of those conditions are true, the capertillar has been taxed, and must enter the dead state
				int capertillarX = capertillar.getPosition().x;
				int capertillarY = capertillar.getPosition().y;
				taxesWin = false;
				capertillarFake.setTexture(&capertillarDeadTexture);
				capertillarFake.setSize(sf::Vector2f(190, 90));
				capertillarFake.setPosition(capertillarX, capertillarY);
				capertillarFake.setWindow(window);
				sfx.playSoundbyName("splat");
			}
		}
	}
}

bool Taxes::getWin() {
	if (taxesWin) {
		restartGame();
		return true;
	}
	else {
		restartGame();
		return false;
	}
}

void Taxes::restartGame() {
	resetPositions();
	taxesWin = true;
}

void Taxes::resetLetters() {
	int offset = 250;
	for (int i = 0; i < NUM_LETTERS; i++) {
		letter[i].dead = false;
		letter[i].setPosition(rand() % 1100, (offset - 400));
		offset -= 260;
	}
}

void Taxes::resetPositions() {
	// Reset caterpillar
	capertillar.setTexture(&capertillarTexture); // Reset to alive texture
	capertillar.setPosition(600, 660);

	// Reset letters
	resetLetters();

	// Reset timers and state
	elapsedTime = 0.0f;
}

void Taxes::increaseDifficulty() {
	
	NUM_LETTERS++;

	//This formula is used that the cooldown will never reach 0 but will always get closer
	float decreaseT = 0.6 / letterSpawnCooldown;
	letterSpawnCooldown = letterSpawnCooldown - decreaseT;
	

	letter.resize(NUM_LETTERS);
}

void Taxes::render() {
	beginDraw();
	window->draw(TaxesBG);
	for (int i = 0; i < NUM_LETTERS; i++) {
		if (letter[i].dead == false) {
			window->draw(letter[i]);
		}
	}
	if (taxesWin) {
		window->draw(capertillar);
	}
	else {
		window->draw(capertillarFake);
	}

}
