#include "Light.h"
#include "FlappyMothLevel.h"


Light::Light() {
	srand(time(0));
	y = rand() % 544;
	top = sf::Vector2f(426, 0);
	speed = 150.f;
	accel = 100.f;
	direction = sf::Vector2f(0, 0);

	if (y < middle.y) {
		travelDown = true;
	}
	else {
		travelDown = false;
	}

	lightTe.loadFromFile("gfx/lightCircle.png");
	setSize(sf::Vector2f(256, 256));
	setPosition(500, y);
	setTexture(&lightTe);

	originalSize = sf::Vector2f(256, 256); // Set this to your original size
	
}
Light::~Light() {}

void Light::update(float dt) {
	bottom = sf::Vector2f(426, window->getSize().y - 356);
	middle = sf::Vector2f(426, bottom.y / 2);

	if (travelDown) {
		if (getPosition().y < middle.y) {

			target = middle;
		}
		else if (getPosition().y == bottom.y) {

			travelDown = false;
		}
		else {

			target = bottom;
		}
	}
	else {
		if (getPosition().y < middle.y) {

			target = top;

		}
		else if (getPosition().y == top.y) {

		}
		else {

			target = middle;
		}
	}

	direction.y = target.y + getPosition().y;
	direction = VectorHelper::normalise(direction);


	if (getPosition().y < middle.y) {
		velocity += (direction * accel) * dt;
	}
	else {
		velocity -= (direction * accel) * dt;
	}

	setPosition(getPosition() + (velocity * dt));
}

void Light::setScale(float scaleX, float scaleY) {
	GameObject::setScale(scaleX, scaleY);
	
	setCollisionBox(sf::FloatRect(100, 0, 14, 256 * scaleY));
}