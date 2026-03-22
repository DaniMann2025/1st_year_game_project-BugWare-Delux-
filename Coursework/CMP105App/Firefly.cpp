#include "Firefly.h"
#include <ctime>

Firefly::Firefly() {
	//fireflies load as off (thorax dull) by defult
	fireflyTex.loadFromFile("gfx/fireflySpritesheet.png");
	setSize(sf::Vector2f(120, 90));
	setTexture(&fireflyTex);

	//setting up firefly animation
	fireflyLight.addFrame(sf::IntRect(120, 0, 120, 90));
	fireflyLight.addFrame(sf::IntRect(0, 0, 120, 90));

	fireflyDark.addFrame(sf::IntRect(240, 0, 120, 90));
	fireflyDark.addFrame(sf::IntRect(360, 0, 120, 90));
	
	
	fireflyDark.setFrameSpeed(8.f / 10.f);
	fireflyLight.setFrameSpeed(8.f / 10.f);

	currentAnimation = &fireflyDark;
	setTextureRect(currentAnimation->getCurrentFrame());

	on = false;
	onPrior = false;
	//ensures the sequence of fireflies is random each time the program is ran
	srand(time(0));
}

Firefly::~Firefly() {};

bool Firefly::getOn() {
	return on;
}

void Firefly::setOn(bool newOn) {
	on = newOn;
}

//handles appearence of firelies
void Firefly::updateAp(float dt) {
	currentAnimation->animate(dt);
	setTextureRect(currentAnimation->getCurrentFrame());

	if (on == true && onPrior == false) {
		onPrior = true;
		currentAnimation = &fireflyLight;
		currentAnimation->reset();
		setTextureRect(currentAnimation->getCurrentFrame());
	}
	else if (on == false && onPrior == true){
		onPrior = false;
		currentAnimation = &fireflyDark;
		currentAnimation->reset();
		setTextureRect(currentAnimation->getCurrentFrame());
	}
}

//detects if the sprite has been clicked with the left mouse
void Firefly::handleInput() {
	bool clicked = false;
	if ((input->getMouseX() <= getPosition().x + 120) && (input->getMouseX() >= getPosition().x ) && (input->getMouseY() <= getPosition().y + 90) && (input->getMouseY() >= getPosition().y) && (input->isLeftMousePressed()) && (clicked == false)) {
		clicked = true;
		if (on) {
			sound.playSoundbyName("offDing");
			on = false;
		}
		else {
			sound.playSoundbyName("onDing");
			on = true;
		}
	}
}

void Firefly::randomiseOn() {
	
	if (rand() % 2) {
		on = true;
	}
}

void Firefly::off() {
	on = false;
}

//checks if all the fireflies in the list match with their counterparts
bool Firefly::checkWon(Firefly fireflies[10]) {
	bool matching = true;
	for (int i = 0; i < 5; i++) {
		if (fireflies[i].getOn() != fireflies[i + 5].getOn()) {
			//if any fireflies don't match, matching is set to false
			matching = false;
		}
	}
	return matching;
}