#include "SpiderLevel.h"



SpiderLevel::SpiderLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
    window = hwnd;
    input = in;
    gameState = gs;
    audio = aud;
    numberFlies = NUM_FLIES;

    // Load fly texture once
    if (!flyTexture.loadFromFile("gfx/Fly.png")) {
        std::cout << "Error - Failed to load \"Fly.png\"" << std::endl;
    }

    spidery.setInput(in);
    spidery.setWindow(window);

    // Initialize flies vector
    flies.resize(NUM_FLIES);
    for (int i = 0; i < NUM_FLIES; i++) {
        flies[i].setTexture(&flyTexture);  // Set the texture
        flies[i].setWindow(window);
        flies[i].revive();
        flies[i].setPosition(sf::Vector2f(
            (rand() % (window->getSize().x - 400)) + 200,
            (rand() % (window->getSize().y - 400)) + 200
        ));
    }

    _isWin = false;

    if (!backgroundTexture.loadFromFile("gfx/webBackground.png"))
    {
        std::cout << "Error - Failed to load \"webBackground.png\"";
    }

    background.setTexture(&backgroundTexture);
    background.setSize(sf::Vector2f(1200, 900));
    background.setPosition(sf::Vector2f(0, 0));
}

SpiderLevel::~SpiderLevel()
{
}


void SpiderLevel::handleInput(float dt)
{
    spidery.handleInput(dt);
}

void SpiderLevel::update(float dt)
{
    spidery.update(dt);

    for (int i = 0; i < numberFlies; i++)
    {
        flies[i].update(dt);

        if (flies[i].isAlive() && Collision::checkBoundingBox(&spidery, &flies[i]))
        {
            flies[i].kill();
            spidery.ateFly();
            audio->playSoundbyName("crunch");

            if (spidery.getAte() == numberFlies)
            {
                _isWin = true;
            }
        }
    }
}

void SpiderLevel::render()
{
    beginDraw();
    window->setMouseCursorVisible(true);

    window->draw(background);

    for (int i = 0; i < numberFlies; i++)
    {
        if (flies[i].isAlive())
        {
            window->draw(flies[i]);
        }
    }

    window->draw(spidery);
}

bool SpiderLevel::isWin()
{
    if (_isWin) {
        restartGame();
        return true;
    }
    resetPositions();
    return false;
    
    
}

void SpiderLevel::restartGame() {
    resetPositions();
    _isWin = true;
}

void SpiderLevel::resetPositions() {
    // Reset spider
    spidery.setPosition(sf::Vector2f(417, 300));
    spidery.resetAte();

    // Reset all flies (including any new ones)
    for (int i = 0; i < NUM_FLIES; i++) {
        if (!flies[i].isInitialized()) {
            flies[i].setWindow(window);
        }
        flies[i].revive();
        flies[i].setPosition(sf::Vector2f(
            (rand() % (window->getSize().x - 400)) + 200,
            (rand() % (window->getSize().y - 400)) + 200
        ));
    }
    _isWin = false;
}


void SpiderLevel::increaseDifficulty() {
    int oldCount = NUM_FLIES;
    NUM_FLIES++;
    numberFlies = NUM_FLIES;

    flies.resize(NUM_FLIES);

    // Initialize new flies
    for (int i = oldCount; i < NUM_FLIES; i++) {
        flies[i].setTexture(&flyTexture);
        flies[i].setWindow(window);
        flies[i].revive();
        flies[i].setPosition(sf::Vector2f(
            (rand() % (window->getSize().x - 400)) + 200,
            (rand() % (window->getSize().y - 400)) + 200
        ));
    }

    resetPositions();
}