#include "Slasher.h"
using namespace std;

//set up Variables 
int mouseX;
int mouseY;
int ouchCount = 0;
bool rightClicked = true;



Slasher::Slasher(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	// initialise game objects

	//set up font so that if it doest load it says in the console
	if (!font.loadFromFile("font/Emak-Light.ttf"))
	{
		std::cout << "Error loading font\n";
	}

	//Set up Text to say click in the appriorate colour and place
	Click.setFont(font);
	Click.setCharacterSize(75);
	Click.setFillColor(sf::Color::Yellow);
	Click.setStyle(sf::Text::Bold);
	Click.setPosition(960, 400);
	Click.setString("CLICK!");

	//set up background
	backgroundTexture.loadFromFile("gfx/BackgroundAlley.png");
	background.setTexture(&backgroundTexture);
	background.setSize(sf::Vector2f(window->getSize().x, window->getSize().y));

	//set up me and my various damage states
	personTexture[0].loadFromFile("gfx/Ouch1.png");
	personTexture[1].loadFromFile("gfx/Ouch2.png");
	personTexture[2].loadFromFile("gfx/Ouch3.png");
	personTexture[3].loadFromFile("gfx/Ouch4.png");
	personTexture[4].loadFromFile("gfx/Ouch5.png");

	//set up me to be at state one initally and in the right place
	person.setTexture(&personTexture[0]);
	person.setSize(sf::Vector2f(500, 500));
	person.setPosition(sf::Vector2f((window->getSize().x / 4), (300)));
	person.setCollisionBox(sf::FloatRect(0, 0, 500, 500));

	//set up cursor and cursor images made by Jasper May
	cursorTexture[0].loadFromFile("gfx/BigBoss.png");
	cursorTexture[1].loadFromFile("gfx/BigBoss2.png");
	cursor.setTexture(&cursorTexture[0]);
	cursor.setSize(sf::Vector2f(-300, -300));

	//set up the mouse indiactor and set it to initally display the correct button to click
	mouseIndicator.setSize(sf::Vector2f(300, 300));
	mouseIndicator.setPosition(900, 500);
	mouseIndicatorTexture[1].loadFromFile("gfx/mouse-right-click-icon.png");
	mouseIndicatorTexture[0].loadFromFile("gfx/mouse-left-click-icon.png");
	cursor.setTexture(&cursorTexture[0]);
	mouseIndicator.setTexture(&mouseIndicatorTexture[0]);

}

Slasher::~Slasher()
{

}

// handle user input
void Slasher::handleInput(float dt)
{
	//Checks to determine the mouse inputs
	bool leftPress = input->isLeftMousePressed();
	bool rightPress = input->isRightMousePressed();


	if (((leftPress && rightClicked) || (rightPress && !rightClicked))
		&& Collision::checkBoundingBox(&person, sf::Vector2i(input->getMouseX(), input->getMouseY())))
	{
		// Play appropriate sound
		audio->playSoundbyName(rightPress ? "offDing" : "onDing");

		// Increment click count
		currentClicks++; 

		// Toggle required click type
		rightClicked = !rightClicked;

		// Update cursor and indicator
		int cursorState = rightClicked ? 0 : 1; //Check if it's been clicked already
		mouseIndicator.setTexture(&mouseIndicatorTexture[cursorState]);
		cursor.setTexture(&cursorTexture[cursorState]);
	}
}


// Update game objects
void Slasher::update(float dt)
{
	// Update cursor position
	cursor.setPosition(input->getMouseX(), input->getMouseY());

	// Calculate damage percentage (0-1)
	float damagePercent = static_cast<float>(currentClicks) / CLICKS_REQUIRED;

	// Determine which texture to show based on damage percentage
	int newDamageState;
	if (damagePercent >= 1.0f) {
		newDamageState = 4; // Final state
		if (!played) {
			audio->playSoundbyName("splat");
			played = true;
			getWin = true;
		}
	}
	else if (damagePercent >= 0.8f) {
		newDamageState = 3; // Heavy damage
		getWin = false;
	}
	else if (damagePercent >= 0.3f) {
		// Alternate between states 1 and 2 for medium damage
		newDamageState = (currentClicks % 2) + 1; // Gives 1 or 2
		getWin = false;
	}
	else {
		newDamageState = 0; // Initial state
		getWin = false;
	}

	// Only update texture if state changed
	if (newDamageState != damageState) {
		damageState = newDamageState;
		person.setTexture(&personTexture[damageState]);
	}
}

//Difficulty increase
void Slasher::increaseDifficulty() {
	CLICKS_REQUIRED = CLICKS_REQUIRED + 2;
}


// Render level
void Slasher::render()
{
	beginDraw();
	window->setMouseCursorVisible(false);
	//draw all the objects to screen
	window->draw(background);
	window->draw(person);
	window->draw(mouseIndicator);
	window->draw(Click);
	window->draw(cursor);

}

bool Slasher::getWon() {
	resetPositions();
	return getWin ? true : false; 
}

void Slasher::resetPositions() {
	currentClicks = 0;
	damageState = 0;
	rightClicked = true;  // Reset to initial click type
	played = false;      // Reset sound played flag

	// Reset person to initial texture
	person.setTexture(&personTexture[0]);

	// Reset cursor and indicator to initial state
	mouseIndicator.setTexture(&mouseIndicatorTexture[0]);
	cursor.setTexture(&cursorTexture[0]);
}