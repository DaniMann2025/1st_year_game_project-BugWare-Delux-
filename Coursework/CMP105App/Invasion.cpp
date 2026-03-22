#include "Invasion.h"
using namespace std;

Invasion::Invasion(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	//initialise game objects
	cursorTexture[1].loadFromFile("gfx/cross.png");
	cursorTexture[0].loadFromFile("gfx/AntCurser.png");
	//Load in the font and check to see if it doesnt load

	if (!font.loadFromFile("font/invade.ttf"))
	{
		std::cout << "Error loading font\n";
	}

	//set up the text to be displayed intialally 

	DisplayCountry.setFont(font);
	DisplayCountry.setCharacterSize(75);
	DisplayCountry.setFillColor(sf::Color::Magenta);
	DisplayCountry.setStyle(sf::Text::Bold);
	DisplayCountry.setPosition(475, 250);

	//set up the flag to initailly be displayed in under the text

	flag.setSize(sf::Vector2f(174, 114));
	flag.setPosition(500, 350);


	//get a random number to pick country

	srand(time(0));

	countryToInvade = rand() % 7; //randomly picks which country

	reset();


	//Set flag Texture to country
	flag.setTexture(&flagTexture);

	//Set text to instructions 
	DisplayCountry.setString("INVADE! ");


	//Set up Background
	backgroundTexture.loadFromFile("gfx/Domination.png");
	background.setTexture(&backgroundTexture);
	background.setSize(sf::Vector2f(window->getSize().x, window->getSize().y));

	//Set up Winning Background Made by Jamie Wood (because change texture doesnt work for some reasson)
	winTexture.loadFromFile("gfx/AntsWin.png");
	win.setTexture(&winTexture);
	win.setSize(sf::Vector2f(window->getSize().x, window->getSize().y));

	//Set up cursor Made by Lily Milroy
	cursor[0].setTexture(&cursorTexture[0]);
	cursor[0].setSize(sf::Vector2f(122.4, 76.8));
}

Invasion::~Invasion()
{

}

//handle user input
void Invasion::handleInput(float dt)
{


	//if the mouse has been clicked and the player has not lost
	if (input->isLeftMousePressed() && lose == false) {

		//Check to see if the player has selected the correct country to invade
		if (Collision::checkBoundingBox(&hitBox[countryToInvade], sf::Vector2i(input->getMouseX(), input->getMouseY()))) {

			if (played == false) {
				audio->playSoundbyName("onDing");
				played = true;
			}

			//set Won to True!
			Won = true;

		}

		//other wise
		else {
			if (played == false) {
				audio->playSoundbyName("smack");
				played = true;
			}
			//The player has lost
			lose = true;

		}

	}
}

// Update game objects
void Invasion::update(float dt)
{
	//Track cursor icon to mouse
	int mouseX = input->getMouseX();
	int mouseY = input->getMouseY();

	std::string mouseMoment = std::to_string(mouseX) + " " + std::to_string(mouseY);
	cursor[0].setPosition(mouseX, mouseY);
	cursor[1].setPosition(mouseX, mouseY);

	//if won is true
	if (Won == true) {

		//set flag to be in the flag in the winning image
		flag.setPosition(240, 300);

		//set Text to Display winning propaganda text
		DisplayCountry.setCharacterSize(50);
		DisplayCountry.setFillColor(sf::Color::Red);
		DisplayCountry.setPosition(325, 5);
		DisplayCountry.setString("A NEW ERA DAWNS APON US!");
		
		//set Cursor image to be in the flag to signify the golden age of the ants 
		cursor[0].setPosition(265, 325);


	}

	//or if lose is true
	else if (lose == true) {

		//set the cursor to display an X because player choose poorly
		cursor[1].setSize(sf::Vector2f(100, 100));
		cursor[1].setTexture(&cursorTexture[1]);

	}


}

bool Invasion::getWon() {

	//Check condition
	if (Won) {

		reset();
		return true;
	}
	else {

		reset();
		return false;
	}

}



void Invasion::reset() {
	// Reset game state variables
	Won = false;
	lose = false;
	played = false;

	// Reset country selection and reload everything
	countrySelect();

	// Reset display text properties
	DisplayCountry.setCharacterSize(75);
	DisplayCountry.setFillColor(sf::Color::Magenta);
	DisplayCountry.setPosition(475, 250);
	DisplayCountry.setString("INVADE! ");

	// Completely reset the flag
	flag.setSize(sf::Vector2f(174, 114));  // Original size
	flag.setPosition(500, 350);            // Original position
	flag.setTexture(&flagTexture, true);   // Force texture update

	// Reset cursor
	cursor[0].setTexture(&cursorTexture[0]);
	cursor[0].setSize(sf::Vector2f(122.4, 76.8));
}



void Invasion::countrySelect()
{
	countryToInvade = rand() % 7; //randomly picks which country 

	switch (countryToInvade) {
	case 0:


		//Load appropriate Flag Texture
		flagTexture.loadFromFile("gfx/CanadianFlag.png");


		//Load appropriate Hitbox
		hitBox[0].setSize(sf::Vector2f(492, 206));
		hitBox[0].setPosition(70.6, 26);
		hitBox[0].setCollisionBox(sf::FloatRect(0, 0, 492, 206));

		break;

	case 1: //Brazil
		//Load appropriate Flag Texture
		flagTexture.loadFromFile("gfx/BrazilianFlag.png");

		hitBox[1].setSize(sf::Vector2f(230, 245));
		hitBox[1].setPosition(345, 498);
		hitBox[1].setCollisionBox(sf::FloatRect(0, 0, 492, 206));

		break;
	case 2: //Scotland
		//Load appropriate Flag Texture
		flagTexture.loadFromFile("gfx/ScottishFlag.png");

		//Load appropriate Hitbox
		hitBox[2].setSize(sf::Vector2f(40, 40));
		hitBox[2].setPosition(750, 145);
		hitBox[2].setCollisionBox(sf::FloatRect(0, 0, 492, 206));

		break;
	case 3: //France
		//Load appropriate Flag Texture
		flagTexture.loadFromFile("gfx/FrenchFlag.png");

		//Load appropriate Hitbox
		hitBox[3].setSize(sf::Vector2f(60, 60));
		hitBox[3].setPosition(770, 205);
		hitBox[3].setCollisionBox(sf::FloatRect(0, 0, 492, 206));

		break;
	case 4: //South Africa
		//Load appropriate Flag Texture
		flagTexture.loadFromFile("gfx/SouthAfricanFlag.png");

		//Load appropriate Hitbox
		hitBox[4].setSize(sf::Vector2f(110, 80));
		hitBox[4].setPosition(870, 670);
		hitBox[4].setCollisionBox(sf::FloatRect(0, 0, 492, 206));

		break;
	case 5: //Germany
		//Load appropriate Flag Texture
		flagTexture.loadFromFile("gfx/germanFlag.png");

		//Load appropriate Hitbox
		hitBox[5].setSize(sf::Vector2f(110, 80));
		hitBox[5].setPosition(790, 150);
		hitBox[5].setCollisionBox(sf::FloatRect(0, 0, 492 / 2, 206 / 2));

		break;
	case 6: //Israel
		//Load appropriate Flag Texture
		flagTexture.loadFromFile("gfx/IsraeliFlag.png");

		//Load appropriate Hitbox
		hitBox[6].setSize(sf::Vector2f(50, 50));
		hitBox[6].setPosition(970, 290);
		hitBox[6].setCollisionBox(sf::FloatRect(0, 0, 50, 50));

		break;
	}

	flag.setTexture(&flagTexture, true);
	flag.setSize(sf::Vector2f(174, 114));
	flag.setPosition(500, 350);
}



// Render level
void Invasion::render()
{
	window->setMouseCursorVisible(true);
	beginDraw();

	// Display while making a guess
	if (Won == false) {
		window->draw(background);
		window->draw(DisplayCountry);
		window->draw(flag);
		window->draw(cursor[0]);

	}

	if ((lose == true) && (Won == false)) {
		window->draw(cursor[1]);
	}

	//Display if guess was correct!
	if (Won == true) {
		window->draw(win);
		window->draw(flag);
		window->draw(DisplayCountry);
		window->draw(cursor[0]);
	}

	
}

