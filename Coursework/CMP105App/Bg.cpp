#include "bg.h"
void Bg::curtainR(float dt) {
	setVelocity(sf::Vector2f(-1200, 0));
	Bg::move(velocity * dt);
}
void Bg::curtainL(float dt) {
	setVelocity(sf::Vector2f(1200, 0));
	Bg::move(velocity * dt);
}