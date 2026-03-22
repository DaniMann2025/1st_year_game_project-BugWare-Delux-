#include "FlappyMothLevel.h"

FlappyMothLevel::FlappyMothLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{

	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	bgTe.loadFromFile("gfx/mothBackground.png");
	bg.setSize(sf::Vector2f(1200, 900));
	bg.setTexture(&bgTe);
	bg.setPosition(0, 0);

	lightBack.setWindow(hwnd);
	moth.setWindow(hwnd);
	moth.setInput(in);
	moth.setCollisionBox(sf::FloatRect(29, 50, 61, 10));
	
	lightBack.setCollisionBox(sf::FloatRect(128 - 7, 0, 14, 256)); 
	

	moth.setScale(1.0f, 1.0f);
	lightBack.setScale(1.0f, 1.0f);
	lightFront.setRadius(128.0f);
	lightFront.setOrigin(lightFront.getRadius(), lightFront.getRadius());
	lightFront.setPosition(lightBack.getPosition());

	won = false;
}

FlappyMothLevel::~FlappyMothLevel() {};

void FlappyMothLevel::update(float dt) {


	moth.update(dt);
	lightBack.update(dt);

	// Scale the moon (lightBack)
	lightBack.setScale(sizeReduce, sizeReduce);

	// Scale and center the lightFront (halo effect)
	float newRadius = 128.0f * sizeReduce;
	lightFront.setRadius(newRadius);
	lightFront.setOrigin(newRadius, newRadius); // Keep origin at center

	// Get the moon's center position
	sf::Vector2f moonCenter = lightBack.getPosition();

	// Position the lightFront at the same center
	lightFront.setPosition(moonCenter);

	if (input->isPressed(sf::Keyboard::Space)) {
		audio->playSoundbyName("flap");
	}

	if (Collision::checkBoundingBox(&moth, &lightBack)) {
		won = true;
		
	}
	else {
		won = false;
		
	}

};

void FlappyMothLevel::handleInput(float dt) {
	moth.handleInput(dt);
};


void FlappyMothLevel::render() {
	beginDraw();
	window->draw(bg);
	window->draw(lightBack);
	window->draw(moth);
	//window->draw(lightFront);
	
};

bool FlappyMothLevel::getWon() {
	return won;
}

//MOON REDUCE
void FlappyMothLevel::increaseDifficulty() {
	
	float reduceSizeNUM = sizeReduce / 8;
	sizeReduce = sizeReduce - reduceSizeNUM;
}