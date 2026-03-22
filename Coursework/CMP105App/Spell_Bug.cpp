#include "JakeMicrogames.h"

JakeMicrogames::JakeMicrogames(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud){
	window = hwnd;
	input = in;
	gameState = gs;
	audio = aud;

	// initialise game objects
	
	
	if (!font.loadFromFile("font/hughIsLife.ttf"))
	{
		std::cout << "Error loading font\n";
	}
	    
	//background
	BackgroundBug.loadFromFile("gfx/lolBackground.png");
	Bugground.setTexture(&BackgroundBug);
	Bugground.setSize(sf::Vector2f(window->getSize().x, window->getSize().y));
	Bugground.setPosition(0, 0);
	Bugground.setWindow(window);

	Board.setSize(sf::Vector2f(800, 500));
	Board.setPosition(200, 100);
	Board.setFillColor(sf::Color::Black);

	Outline.setSize(sf::Vector2f(850, 530));
	Outline.setPosition(180, 80);
	Outline.setFillColor(sf::Color::Green);

	Stand.setSize(sf::Vector2f(50, 100));
	Stand.setPosition(600,600);
	Stand.setFillColor(sf::Color::White);

	text.setFont(font);
	text.setString("B   U   G");
	text.setCharacterSize(140);
	text.setPosition(360, 250);
}
JakeMicrogames::JakeMicrogames() {

}
JakeMicrogames::~JakeMicrogames()
{

}

// handle user input
void JakeMicrogames::handleInput(float dt)
{
	// Microgame 1: Press Bug perfectly, 5 seconds to do this

	if ((input->isKeyDown(sf::Keyboard::B)) && (input->isKeyDown(sf::Keyboard::U)) && (input->isKeyDown(sf::Keyboard::G)))
		{
		win = true;
		text.setFillColor(sf::Color::Green);
		if (!isPlayedOn) {
			audio->playSoundbyName("onDing");
			isPlayedOn = true;
			isPlayedOff = false;
		}
	}
	else {
		win = false;
		text.setFillColor(sf::Color::White);
		if (!isPlayedOff) {
			audio->playSoundbyName("offDing");;
			isPlayedOn = false;
			isPlayedOff = true;
		}
	}


}

// Update game objects

void JakeMicrogames::update(float dt)
{
	
}

// Render level

void JakeMicrogames::render()
{
	beginDraw();
	window->draw(Bugground);
	window->draw(Outline);
	window->draw(Board);
	window->draw(Stand);
	window->draw(text);
}

bool JakeMicrogames::getWin() {

	return win;
}