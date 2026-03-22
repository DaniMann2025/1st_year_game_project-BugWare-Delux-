#include "Capertillar.h"
Capertillar::Capertillar() {
	walk.addFrame(sf::IntRect(0, 0, 19, 9));
	walk.addFrame(sf::IntRect(19, 0, 19, 9));
	walk.addFrame(sf::IntRect(38, 0, 19, 9));
	walk.addFrame(sf::IntRect(57, 0, 19, 9));
	walk.addFrame(sf::IntRect(76, 0, 19, 9));
	setTextureRect(walk.getCurrentFrame());
	walk.setFrameSpeed(1.f / 10.f);
}

Capertillar::~Capertillar(){}

void Capertillar::slideR(float dt) {
	setVelocity(400.0f, 0.0f);
	walk.animate(dt);
	setTextureRect(walk.getCurrentFrame());
	
}
void Capertillar::slideL(float dt) {
	setVelocity(-400.0f, 0.0f);
	walk.animate(dt);
	setTextureRect(walk.getCurrentFrame());
	
}
