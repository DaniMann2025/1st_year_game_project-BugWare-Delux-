#include "TaxLetter.h"
TaxLetter::TaxLetter() {
	walk.addFrame(sf::IntRect(0, 0, 34, 51));
	walk.addFrame(sf::IntRect(34, 0, 34, 51));
	walk.setFrameSpeed(1.f / 10.f);
}
TaxLetter::~TaxLetter() {}
void TaxLetter::fall(float dt) {
	walk.animate(dt);
	setTextureRect(walk.getCurrentFrame());
}