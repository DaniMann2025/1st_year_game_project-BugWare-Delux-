#include "Pray.h"


//set up variables
bool previouslyPressed[4];
float KeyDistance = 250;
int buttonPressed = 0;
char PRAY[4] = { 'P', 'R', 'A', 'Y' };

Pray::Pray(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;
	//for each key pressed do on ding
	// initialise game objects

	//Load in the font and say if something hs gone wrong
	if (!font.loadFromFile("font/arial.ttf"))
	{
		std::cout << "Error loading font\n";
	}

	//set up all 4 keys and distance them 
	for (int i = 0; i < 4; i++) {


		//set up Keys with appropriate letter
		Letters[i].setFont(font);
		Letters[i].setPosition(800, 300);
		Letters[i].setCharacterSize(100); // in pixels, not points!
		Letters[i].setFillColor(sf::Color::Black);
		Letters[i].setStyle(sf::Text::Bold);
		Letters[i].setPosition(KeyDistance, 700);
		Letters[i].setString(PRAY[i]);

		//set up Keys to be white intially 
		Keys[i].setFillColor(sf::Color::White);
		Keys[i].setSize(sf::Vector2f(100, 100));
		Keys[i].setPosition(sf::Vector2f(KeyDistance, 700));

		//add to the distance of the keys
		KeyDistance = KeyDistance + 200;

	}

	//Set up the athiest background intially 
	MantisbgTexture[0].loadFromFile("gfx/BlackScreen.png");
	MantisBackground[0].setTexture(&MantisbgTexture[0]);
	MantisBackground[0].setSize(sf::Vector2f(window->getSize().x, window->getSize().y));

	//set up the The Holy Background Made by Lily Milroy
	MantisbgTexture[1].loadFromFile("gfx/Holymantisbg.png");
	MantisBackground[1].setTexture(&MantisbgTexture[1]);
	MantisBackground[1].setSize(sf::Vector2f(window->getSize().x, window->getSize().y));

	//set up athiest Mantis Made by Lily Milroy
	MantisTexture[0].loadFromFile("gfx/Mantis.png");
	Mantis[0].setTexture(&MantisTexture[0]);
	Mantis[0].setSize(sf::Vector2f(1224, 768));
	Mantis[0].setPosition(10, 0);

	//Set up Holy Mantis Made by Lily Milroy
	MantisTexture[1].loadFromFile("gfx/Mantis2.png");
	Mantis[1].setTexture(&MantisTexture[1]);
	Mantis[1].setSize(sf::Vector2f(1224, 768));
	Mantis[1].setPosition(10, 0);



}

Pray::~Pray()
{
}

//handle user input
void Pray::handleInput(float dt)
{

	//Check if The keys P R A Y have been pressed 

	//If key is pressed 
	if (input->isKeyDown(sf::Keyboard::P))
	{
		//Check if this key has already been pressed 
		if (previouslyPressed[0] == false) {
			audio->playSoundbyName("onDing");

			//set the key to display as green to show it has been pressed  
			Keys[0].setFillColor(sf::Color::Green);

			//if it hasent set it so it cant be pressed again
			previouslyPressed[0] = true;

			//set it to add one to the total number of buttons pressed
			buttonPressed = buttonPressed + 1;
		}
	}
	//If key is pressed 
	if (input->isKeyDown(sf::Keyboard::R) && previouslyPressed[0])
	{
		//Check if this key has already been pressed 
		if (previouslyPressed[1] == false) {

			//set the key to display as green to show it has been pressed  
			Keys[1].setFillColor(sf::Color::Green);
			audio->playSoundbyName("onDing");

			//if it hasent set it so it cant be pressed again
			previouslyPressed[1] = true;

			//set it to add one to the total number of buttons pressed
			buttonPressed = buttonPressed + 1;
		}
	}
	if (input->isKeyDown(sf::Keyboard::A) && previouslyPressed[1])
	{
		//Check if this key has already been pressed 	
		if (previouslyPressed[2] == false) {

			//set the key to display as green to show it has been press
			audio->playSoundbyName("onDing");
			Keys[2].setFillColor(sf::Color::Green);

			//if it hasent set it so it cant be pressed again
			previouslyPressed[2] = true;

			//set it to add one to the total number of buttons pressed
			buttonPressed = buttonPressed + 1;
		}
	}
	if (input->isKeyDown(sf::Keyboard::Y) && previouslyPressed[2])
	{
		//Check if this key has already been pressed 	
		if (previouslyPressed[3] == false) {

			//set the key to display as green to show it has been press
			Keys[3].setFillColor(sf::Color::Green);

			//if it hasent set it so it cant be pressed again
			previouslyPressed[3] = true;

			//set it to add one to the total number of buttons pressed
			buttonPressed = buttonPressed + 1;
			
			audio->playSoundbyName("onDing");
		}
	}

	//if ALL buttons have been pressed
	if (buttonPressed == 4) {
		if (played == false) {
			audio->playSoundbyName("onDing");
			played = true;
		}
		//win is now true!
		win = true;


	}



}


// Update game objects
void Pray::update(float dt)
{
}

// Render level
void Pray::render()
{
	beginDraw();

	//if the player has not won draw the athiest mantis
	if (win == false) {
		window->draw(MantisBackground[0]);
		window->draw(Mantis[0]);
		for (int i = 0; i < 4; i++) {
			window->draw(Keys[i]);
			window->draw(Letters[i]);
		}
	}

	//If the Player has Won Then let the mantis asend to the holy realm
	if (win == true) {
		window->draw(MantisBackground[1]);
		window->draw(Mantis[1]);
		for (int i = 0; i < 4; i++) {
			window->draw(Keys[i]);
			window->draw(Letters[i]);
		}

	}

}

bool Pray::getWon() {
	if (win) {
		reset();
		return true;
	}
	else {
		reset();
		return false;
	}

}

void Pray::reset()
{
	// Reset all key pressed states
	for (int i = 0; i < 4; i++) {
		previouslyPressed[i] = false;
		Keys[i].setFillColor(sf::Color::White); 
	}

	buttonPressed = 0;

	win = false;
	played = false;

	KeyDistance = 250;
	for (int i = 0; i < 4; i++) {
		Keys[i].setPosition(sf::Vector2f(KeyDistance, 700));
		Letters[i].setPosition(KeyDistance, 700);
		KeyDistance += 200;
	}
}