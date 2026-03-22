#include "BeeLevel.h"


BeeLevel::BeeLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
    window = hwnd;
    input = in;
    gameState = gs;
    audio = aud;

   

    bee.setInput(input);
    bee.setWindow(window);

    // Load textures
    if (!hiveBackground.loadFromFile("gfx/hiveBackground.png")) {
        std::cout << "Error loading hiveBackground.png\n";
    }
    if (!stingerSprite.loadFromFile("gfx/Stinger.png")) {
        std::cout << "Error loading Stinger.png\n";
    }
    if (!waspTexture.loadFromFile("gfx/waspSpriteSheet.png")) {
        std::cout << "Error loading Wasp.png\n";
    }

    background.setTexture(&hiveBackground);
    background.setSize(sf::Vector2f(1200, 900));
    background.setPosition(0, 0);

    // Initialize game state
    _isWin = false;
    _waspsKilled = 0;

    // Initialize wasps
    wasps.resize(NUM_WASPS);
    initialEnemyPos.resize(NUM_WASPS);

    // Set initial positions
    for (int i = 0; i < NUM_WASPS; i++) {
        initialEnemyPos[i] = sf::Vector2f((rand() % 300) + 1000, (rand() % 500) + 200);
        wasps[i].setPosition(initialEnemyPos[i]);
        wasps[i].spawn();
        wasps[i].setTexture(&waspTexture);
    }
}

BeeLevel::~BeeLevel()
{
    // Clear all vectors to ensure proper cleanup
    wasps.clear();
    stingers.clear();
    initialEnemyPos.clear();
}


bool BeeLevel::isWin()
{
    if (_isWin) {
        restartGame();
        return true;
    }
    restartGame();
    return false;
    // Note: Don't call restartGame() here - let the game state manager handle it
}

void BeeLevel::handleInput(float dt)
{
    bee.handleInput(dt);

    // Stinger fire with limit
    if (input->isPressed(sf::Keyboard::Space) && stingers.size() < 5) {
        Stinger stinger;
        stinger.init(sf::Vector2f(bee.getPosition().x + 87, bee.getPosition().y + 40), &stingerSprite);
        stingers.push_back(stinger);
    }
}

void BeeLevel::update(float dt)
{
    bee.update(dt);

    // Update and remove dead stingers (safe method)
    for (auto it = stingers.begin(); it != stingers.end(); ) {
        it->update(dt);
        if (!it->isAlive()) {
            it = stingers.erase(it);
        }
        else {
            ++it;
        }
    }

    // Update wasps
    for (auto& wasp : wasps) {
        wasp.update(dt);
    }

    // Check collisions
    for (auto& wasp : wasps) {
        if (!wasp.isAlive()) continue;

        for (auto& stinger : stingers) {
            if (stinger.isAlive() && Collision::checkBoundingBox(&wasp, &stinger)) {
                wasp.kill();
                stinger.kill();
                audio->playSoundbyName("smack");
                _waspsKilled++;

                if (_waspsKilled >= NUM_WASPS) {
                    _isWin = true;
                }
            }
        }
    }
}

void BeeLevel::restartGame() {
    resetPositions();
    _isWin = false;
}

void BeeLevel::resetPositions() {
    _waspsKilled = 0;
    bee.setPosition(PlayerPos);
    stingers.clear();

    for (int i = 0; i < NUM_WASPS; i++) {
        wasps[i].setPosition(initialEnemyPos[i]);
        wasps[i].spawn();
    }
}

void BeeLevel::increaseDifficulty() {
    NUM_WASPS++;

    size_t currentSize = wasps.size();

    // Resize vectors
    wasps.resize(NUM_WASPS);
    initialEnemyPos.resize(NUM_WASPS);
    
    // Initialize new wasps
    for (int i = currentSize; i < NUM_WASPS; i++) {
        // Set random starting position (right side of screen)
        float startX = (rand() % 300) + 1000;  // Between 1000-1300
        float startY = (rand() % 500) + 200;   // Between 200-700
        initialEnemyPos[i] = sf::Vector2f(startX, startY);
        
        // Initialize wasp properties
        wasps[i].setTexture(&waspTexture);
        wasps[i].setSize(sf::Vector2f(50, 50));
        wasps[i].setPosition(initialEnemyPos[i]);
        wasps[i].setVelocity(sf::Vector2f(-((rand() % 50) + 130), 0)); // Random speed 130-180
        wasps[i].setWindow(window);
        wasps[i].spawn();
    }
}


void BeeLevel::render()
{
    beginDraw();
    window->draw(background);
    window->draw(bee);

    for (auto& wasp : wasps) {
        if (wasp.isAlive()) {
            window->draw(wasp);
        }
    }

    for (auto& stinger : stingers) {
        window->draw(stinger);
    }
    
}


