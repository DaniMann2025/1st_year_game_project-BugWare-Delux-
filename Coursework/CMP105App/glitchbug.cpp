#include "Glitchbug.h"
#include <iostream>
Glitchbug::Glitchbug() {
	walk.addFrame(sf::IntRect(0, 0, 11, 11));
	walk.addFrame(sf::IntRect(11, 0, 11, 11));
	walk.addFrame(sf::IntRect(22, 0, 11, 11));
	walk.addFrame(sf::IntRect(33, 0, 11, 11));
	walk.setFrameSpeed(1.f / 10.f);
}
Glitchbug::~Glitchbug() {

}
void Glitchbug::Scuttle(float dt) {
	glitchbugX = Glitchbug::getPosition().x;
	glitchbugY = Glitchbug::getPosition().y;
	int xLimit = window->getSize().x;
	int yLimit = window->getSize().y;
	if (glitchbugX > xLimit - 150) {//xLimit - 150 = 1050
		velocity.x = -300;
	}
	if (glitchbugX < 94) {
		velocity.x = 300;
	}
	if (glitchbugY > yLimit - 150) {//yLimit - 150 = 750
		velocity.y = -300;
	}
	if (glitchbugY < 90) {
		velocity.y = 300;
	}
	Glitchbug::move(velocity * dt);
	walk.animate(dt);
	setTextureRect(walk.getCurrentFrame());
	//Glitchbug::rotate(100.0f * dt);
}
