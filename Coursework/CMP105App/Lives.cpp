#include "Lives.h"
Lives::Lives() {
	livesTe.loadFromFile("gfx/antHeart.png");
	setSize(sf::Vector2f(90, 60));
	setTexture(&livesTe);
	livesTe.setSmooth(true);
	livesAnim.addFrame(sf::IntRect(0, 0, 120, 90));
	livesAnim.addFrame(sf::IntRect(120, 0, 120, 90));
	setTextureRect(livesAnim.getCurrentFrame());
}

Lives::~Lives() {}

void Lives::updateLives(int lives, float dt) {
	livesAnim.animate(dt);
	setTextureRect(livesAnim.getCurrentFrame());
}