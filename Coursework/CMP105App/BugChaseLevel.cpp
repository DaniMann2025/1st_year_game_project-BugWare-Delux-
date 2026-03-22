#include "BugChaseLevel.h"

bugChaseLevel::bugChaseLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
    // Initialize BaseLevel members
    window = hwnd;
    input = in;
    gameState = gs;
    audio = aud;

    // initialise game objects

    
    spooderText.loadFromFile("gfx/spooder.png");
    playerTexture.loadFromFile("gfx/bug_lives-1.png");
    backgroundTexture.loadFromFile("gfx/grassy.png");

    //background
    backgroundView.setTexture(&backgroundTexture);
    backgroundView.setSize(sf::Vector2f(4 * window->getSize().x, 4 * window->getSize().y));
    backgroundView.setPosition(0, 0);
    backgroundView.setWindow(window);

    // Initialize enemies vector with NUM_SPIDERS elements
    enemies.resize(NUM_SPIDERS);
    initialEnemyPositions.resize(NUM_SPIDERS);
    enemyDirections.resize(NUM_SPIDERS);

    // Enemy initialization
    srand(time(0));
    for (int i = 0; i < NUM_SPIDERS; i++) {
        enemies[i].setTexture(&spooderText);
        enemies[i].setSize(sf::Vector2f(300, 300));
        enemies[i].setWindow(window);
        enemies[i].setCollisionBox(0, 0, 200, 200);

        // Better random position range (adjust numbers to fit your game area)
        float randomX = 50 + rand() % 120;
        float randomY = 50 + rand() % 120;
        initialEnemyPositions[i] = sf::Vector2f(randomX, randomY);
        enemies[i].setPosition(initialEnemyPositions[i]);

        // Better random direction (smaller values for smoother movement)
        float dirX = (50 + rand() % 120 - 50);  // -50 to +50
        float dirY = (50 + rand() % 120 - 50);  // -50 to +50
        enemyDirections[i] = sf::Vector2f(dirX, dirY);
        enemies[i].setVelocity(enemyDirections[i]);
    }


    //player
    newPlayer.setTexture(&playerTexture);
    newPlayer.setVelocity(sf::Vector2f(300, 300));
    newPlayer.setInput(input);
    newPlayer.setSize(sf::Vector2f(128, 108));
    newPlayer.setCollisionBox(0, 0, 128, 108);
    newPlayer.setPosition(initialPlayerPos);

    won = true;
}


bugChaseLevel::~bugChaseLevel()
{
}

void bugChaseLevel::handleInput(float dt) {
    newPlayer.handleInput(dt);
}

void bugChaseLevel::update(float dt) {
    newPlayer.update(dt);

    // Boundary check
    sf::Vector2f playerPos = newPlayer.getPosition();
    sf::Vector2f playerSize = newPlayer.getSize();
    sf::Vector2u windowSize = window->getSize();

    if (playerPos.x < 0) {
        newPlayer.setPosition(0, playerPos.y);
    }
    if (playerPos.x + playerSize.x > windowSize.x) {
        newPlayer.setPosition(windowSize.x - playerSize.x, playerPos.y);
    }
    if (playerPos.y < 0) {
        newPlayer.setPosition(playerPos.x, 0);
    }
    if (playerPos.y + playerSize.y > windowSize.y) {
        newPlayer.setPosition(playerPos.x, windowSize.y - playerSize.y);
    }

    // Update enemies
    for (int i = 0; i < NUM_SPIDERS; i++) {
        // Get current position and velocity
        sf::Vector2f currentPos = enemies[i].getPosition();
        sf::Vector2f velocity = enemies[i].getVelocity();
        sf::Vector2f size = enemies[i].getSize();

        // Apply movement
        enemies[i].setPosition(currentPos + velocity * dt);

        // Boundary checking and bounce
        if (currentPos.x <= 0 || currentPos.x + size.x >= window->getSize().x) {
            enemyDirections[i].x *= -1;
            enemies[i].setVelocity(enemyDirections[i]);
        }
        if (currentPos.y <= 0 || currentPos.y + size.y >= window->getSize().y) {
            enemyDirections[i].y *= -1;
            enemies[i].setVelocity(enemyDirections[i]);
        }

        // Collision check with player
        if (newPlayer.getCollisionBox().intersects(enemies[i].getCollisionBox())) {
            newPlayer.setVelocity(0, 0);
            if (won) {
                audio->playSoundbyName("splat");
                won = false;
            }
        }
    }

    //scroll
    backgroundView.move(-100.00f * dt, 0);

    // Reset background if scrolled too far
    if (backgroundView.getPosition().x + backgroundView.getSize().x < 1500) {
        backgroundView.move(200.00f * dt, 0);
    }
}

void bugChaseLevel::render() {
    beginDraw();
    window->draw(backgroundView);
    for (int n = 0; n < NUM_SPIDERS; n++) {
        window->draw(enemies[n]);
    }
    window->draw(newPlayer);
    
}

bool bugChaseLevel::getWon() {
    if (won) {
        restartGame();
        return true;
    }
    else {
        restartGame();
        return false;
    }
}

void bugChaseLevel::restartGame() {
    resetPositions();
    won = true;
}

void bugChaseLevel::resetPositions() {
    for (int i = 0; i < NUM_SPIDERS; i++) {
        
        if (i >= enemies.size()) {
            enemies.resize(i + 1);
            initialEnemyPositions.resize(i + 1);
            enemyDirections.resize(i + 1);

            enemies[i].setTexture(&spooderText);
            enemies[i].setSize(sf::Vector2f(300, 300));
            enemies[i].setWindow(window);
            enemies[i].setCollisionBox(0, 0, 200, 200);
        }

        // Set random position
        float randomX = 50 + rand() % 120;
        float randomY = 50 + rand() % 120;
        initialEnemyPositions[i] = sf::Vector2f(randomX, randomY);
        enemies[i].setPosition(initialEnemyPositions[i]);

        // Set random direction
        float dirX = (50 + rand() % 120 - 50);
        float dirY = (50 + rand() % 120 - 50);
        enemyDirections[i] = sf::Vector2f(dirX, dirY);
        enemies[i].setVelocity(enemyDirections[i]);
    }

    newPlayer.setPosition(initialPlayerPos);
    newPlayer.setVelocity(sf::Vector2f(300, 300));
}



void bugChaseLevel::increaseDifficulty() {
    NUM_SPIDERS++;

    // Resize all vectors to match the new NUM_SPIDERS
    enemies.resize(NUM_SPIDERS);
    initialEnemyPositions.resize(NUM_SPIDERS);
    enemyDirections.resize(NUM_SPIDERS);

    // Initialize the new enemy
    int lastIndex = NUM_SPIDERS - 1;
    enemies[lastIndex].setTexture(&spooderText);
    enemies[lastIndex].setSize(sf::Vector2f(300, 300));
    enemies[lastIndex].setWindow(window);
    enemies[lastIndex].setCollisionBox(0, 0, 200, 200);

    // Set random position for new enemy
    float randomX = 50 + rand() % 120;
    float randomY = 50 + rand() % 120;
    initialEnemyPositions[lastIndex] = sf::Vector2f(randomX, randomY);
    enemies[lastIndex].setPosition(initialEnemyPositions[lastIndex]);

    // Set random direction for new enemy
    float dirX = (50 + rand() % 120 - 50);
    float dirY = (50 + rand() % 120 - 50);
    enemyDirections[lastIndex] = sf::Vector2f(dirX, dirY);
    enemies[lastIndex].setVelocity(enemyDirections[lastIndex]);

    //std::cout << "difficulty increase " << NUM_SPIDERS << std::endl;
}