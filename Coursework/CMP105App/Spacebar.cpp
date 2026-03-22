#include "Spacebar.h"
#include "Level.h"

Level level;

Spacebar::Spacebar(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud) 
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	// initialise game objects

	//setting all the funny bussiness to display on screen

	MuncheringTexture.loadFromFile("gfx/termite.png");

	muncher.setTexture(&MuncheringTexture);
	muncher.setPosition(600, 600);
	muncher.setSize(sf::Vector2f(120, 90));


	BackgroundTexture.loadFromFile("gfx/Beutifualbackground.png");
	Background.setTexture(&BackgroundTexture);
	Background.setSize(sf::Vector2f(window->getSize().x, window->getSize().y));

	Leaves.setSize(sf::Vector2f(300, 200));
	Leaves.setPosition(470, 235);
	Leaves.setFillColor(sf::Color::Green);

	Trunk.setSize(sf::Vector2f(goobledPercent, 515));
	Trunk.setPosition(570, 235);
	Trunk.setFillColor(sf::Color(128, 0, 0, 255));

}

Spacebar::~Spacebar()
{

}

// handle user input
void Spacebar::handleInput(float dt)
{
	// Microgame 2: Mash the Spacebar to make the Termites eat, reach 10 and you win

	if (Counter != SPACE_PRESS)
	{   //if space is pressed
		if ((input->isPressed(sf::Keyboard::Space)))
		{
			// add one to counter and update termite animation
			Counter = Counter + 1;
			goobledPercent = 100/Counter;

			if (Counter == SPACE_PRESS) {
				goobledPercent = 0.0;
			}

			muncher.update(dt);
			audio->playSoundbyName("crunch");
		}
	}
	// if counter = SPACE_PRESS then you have WON! BAZINGA!
	if (Counter == SPACE_PRESS) win = true;
}

// Update game objects
//Shrink the trunk everytime the space bar is pressed
void Spacebar::update(float dt)
{
	Trunk.setSize(sf::Vector2f(goobledPercent, 515));
	//std::cout << Counter << SPACE_PRESS << "\n";
}

// Render level

void Spacebar::render()
{
	beginDraw();
	window->draw(Background);
	window->draw(Trunk);
	window->draw(Leaves);
	window->draw(Text);
	window->draw(muncher);
}

bool Spacebar::getWin() {
	bool result = win;
	if (win) {
		restartGame(); // Only restart if won
	}
	else {
		restartGame();
	}
	return result;
}

void Spacebar::restartGame() {
	Counter = 0;
	win = false;
	goobledPercent = 100.0f; // Reset trunk to full size
	Trunk.setSize(sf::Vector2f(goobledPercent, 515));
}

void Spacebar::increaseDifficulty()
{
	SPACE_PRESS = SPACE_PRESS + 3;
}


