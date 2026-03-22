#include "Muncher.h"
 

Muncher::Muncher() {

	//set up termite animations
	Munchering.addFrame(sf::IntRect(0, 0, 120, 90));
	Munchering.addFrame(sf::IntRect(120, 0, 120, 90));
	Munchering.addFrame(sf::IntRect(240, 0, 120, 90));
	setTextureRect(Munchering.getCurrentFrame());
	
}

 Muncher::~Muncher() {

 }

 void Muncher::update(float dt) {

//set up termite tp update when action happens
	 Munchering.animate(dt);
	 setTextureRect(Munchering.getCurrentFrame());


 }