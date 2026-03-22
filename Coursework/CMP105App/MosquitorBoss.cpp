#include "MosquitorBoss.h"

MosquitorBoss::MosquitorBoss(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud, Level* level) {
    // Initialize BaseLevel members
    window = hwnd;
    input = in;
    gameState = gs;
    audio = aud;

    levelRef = level;

    //Cursor
    cursorTexture.loadFromFile("gfx/gunCursor.png");
    gunCursor.setTexture(&cursorTexture);
    gunCursor.setSize(sf::Vector2f(128, 128));
   
    //Mosquitor

    MosquitorText.loadFromFile("gfx/Mosquitor.png");

    mosquitorItself.setTexture(&MosquitorText);
    mosquitorItself.setInput(input);
    mosquitorItself.setSize(sf::Vector2f(256, 256));
    mosquitorItself.setCollisionBox(0, 0, 256, 256);
    mosquitorItself.setPosition(50, 50);
    
    GunTexture.loadFromFile("gfx/GunPov.png");

    gunShow.setTexture(&GunTexture);
    gunShow.setInput(input);
    gunShow.setSize(sf::Vector2f(750, 500));
    gunShow.setPosition(500, 500);

    //background
    backgroundTexture.loadFromFile("gfx/bossBackground.png");

    bgView.setTexture(&backgroundTexture);
    bgView.setSize(sf::Vector2f(window->getSize().x * 4, window->getSize().y));
    bgView.setPosition(0, 0);
    bgView.setWindow(window);

    gameWin = false;
    clicksLeft = BOSS_HEALTH;
    
    
    //Rocket
    rocketText.loadFromFile("gfx/Rocket.png");
    rocket.setTexture(&rocketText);
    rocket.setSize(sf::Vector2f(128, 128));
    rocket.setCollisionBox(0, 0, 128, 128);
    
    rocketActive = false;
    rocketHits = 0;
    
    rocketTimer.restart();
    
 


    //Health bar initialization
    healthBarBackground.setSize(healthBarSize);
    healthBarBackground.setFillColor(sf::Color(50, 50, 50)); 
    healthBarBackground.setOutlineThickness(2);
    healthBarBackground.setOutlineColor(sf::Color::White);
    healthBarBackground.setPosition(window->getSize().x / 2 - healthBarSize.x / 2, 50);

    healthBar.setSize(healthBarSize);
    healthBar.setFillColor(sf::Color::Red);
    healthBar.setPosition(healthBarBackground.getPosition());

    resetRocketTimer();
}

MosquitorBoss::~MosquitorBoss() {}





void MosquitorBoss::handleInput(float dt) {
    //Don't process input if game is already won
    if (gameWin || mosquitorItself.isDestroyed()) {
        return;
    }

    gunShow.handleInput(dt);

    if (!shootingEnabled) {

        return;
    }

    // Checks to determine the mouse inputs
    bool leftPress = input->isLeftMousePressed();
    bool rightPress = input->isRightMousePressed();

    //Only process if mouse button is pressed
    if ((leftPress || rightPress)) {
        // Play gunshot sound
        audio->playSoundbyName("gunShot");

        //Convert mouse position to world coordinates
        sf::Vector2f mouseWorldPos = window->mapPixelToCoords(sf::Vector2i(input->getMouseX(), input->getMouseY()));

        //Check if mouse click hits the boss
        if (mosquitorItself.getGlobalBounds().contains(mouseWorldPos)) {
            clicksLeft--;
            //std::cout << "Boss hit! Health remaining: " << clicksLeft << std::endl;

            mosquitorItself.setFillColor(sf::Color::Red);
            hitFlashTimer.restart();

            //Check for boss defeat
            if (clicksLeft <= 0) {
                audio->playSoundbyName("explosion");
                MosquitorText.loadFromFile("gfx/Explosion.png");
                shootingEnabled = false; // Disable shooting
                mosquitorItself.Destroyed();
                //gameWin will be set in update when explosion completes
            }
        }
    }

    //Rocket interaction code
    if (rocketActive && !rocket.isDestroyed() && !rocket.isExploding()) {
        sf::Vector2f mousePos = window->mapPixelToCoords(sf::Vector2i(input->getMouseX(), input->getMouseY()));
        if (rocket.getGlobalBounds().contains(mousePos) && (leftPress || rightPress)) {
            rocketHits++;
            //std::cout << "rocket hits left: " << rocketHits << std::endl;

            if (rocketHits >= rocketHP) {
                
                rocket.Destroyed();
                audio->playSoundbyName("rocketDestroyed");
            }
        }
    }
}






void MosquitorBoss::update(float dt)
{

    // Always update core visuals
    gunShow.update(dt);
    bgView.move(-200 * dt, 0);
    gunCursor.setPosition(input->getMouseX() - 64, input->getMouseY() - 64);

    if (bgView.getPosition().x < -3000) {
        bgView.setPosition(0, 0);
    }

    //std::cout << resetTimer.getElapsedTime().asSeconds() << std::endl;

    // Check when gameplay officially starts (curtain opens)
    if (!gameplayStarted && levelRef && !levelRef->getContinueCurtain() ) {
        gameplayStarted = true;
        rocketTimer.restart();  // delay rocket after game begins
    }


    // Handle boss movement and gameplay
    if (!mosquitorItself.isDestroyed()) {
        // Boss movement pattern
        static float theta = 0.0f;
        const float n = 2.f;
        const float k = 8.f;
        const float angularSpeed = 0.1f;
        theta += angularSpeed * dt;

        mosquitorItself.update(dt);

        float r = n * cos(k * theta);
        float centerX = window->getSize().x / 3.0f;
        float centerY = window->getSize().y / 3.0f;
        float newX = centerX + r * cos(theta) * 200.0f;
        float newY = centerY + r * sin(theta) * 200.0f;
        mosquitorItself.setPosition(newX, newY);

        //Reset hit flash
        if (hitFlashTimer.getElapsedTime().asMilliseconds() > 50) {
            mosquitorItself.setFillColor(sf::Color::White);
        }

        //Update health bar
        float healthPercentage = static_cast<float>(clicksLeft) / BOSS_HEALTH;
        healthBar.setSize(sf::Vector2f(healthBarSize.x * healthPercentage, healthBarSize.y));

        if (healthPercentage > 0.5f) {
            healthBar.setFillColor(sf::Color::Green);
        }
        else if (healthPercentage > 0.25f) {
            healthBar.setFillColor(sf::Color::Yellow);
        }
        else {
            healthBar.setFillColor(sf::Color::Red);
        }
    }
    else {
        //Handle boss destruction
        mosquitorItself.update(dt);
        mosquitorItself.setFillColor(sf::Color::White);

        if (mosquitorItself.isExplosionComplete() && !gameWin) {
            gameWin = true;

            //Inform level only once when we've won
            if (levelRef && !levelRef->getWonGame()) {
                levelRef->setWonGame(true);
                levelRef->setContinueCurtain(true);
            }

        }
    }

    //Check if we should reset after the delay
    if (gameWin && resetTimer.getElapsedTime().asSeconds() > 3.0f) {
        forceBossReset();
    }



    //Rocket logic - only if boss is still active
    if (!mosquitorItself.isDestroyed()) {
        // Spawn new rocket with cooldown
       
        //Delay when game starts
        if (rocketSpawnDelayed) {
            if (rocketSpawnDelayTimer.getElapsedTime().asSeconds() > 2.0f) {
                rocketSpawnDelayed = false;
                rocketTimer.restart(); //Start rocket cooldown now
            }
        }
        else if (!rocketActive && rocketTimer.getElapsedTime().asSeconds() > rocketCoolDown) {
            rocket.setPosition(mosquitorItself.getPosition().x + 100,
                mosquitorItself.getPosition().y + 50);
            rocketActive = true;
            rocketHits = 0;
            audio->playSoundbyName("rocketFlying");
            rocket.reset();
        }

        //Update active rocket
        if (rocketActive) {
            rocket.update(dt);

            //Visual feedback for rocket timing
            if (!rocket.isExploding()) {
                float progress = rocket.getWarningProgress();
                // You could use this to show a progress bar or color change
            }

            //Handle explosion completion
            if (rocket.isExplosionComplete()) {
                //Only lose life if this was a natural explosion
                if (rocket.shouldLoseLife() && !rocket.isDestroyed()) {
                    
                    //Close curtains and lose a life
                    if (levelRef && !levelRef->getContinueCurtain()) {
                        audio->playSoundbyName("explosion");
                        levelRef->loseLife(dt);
                        levelRef->setContinueCurtain(true);
                    }
                }

                rocketActive = false;
                rocketTimer.restart();
            }

            //If destroyed by player
            if (rocket.isDestroyed()) {
                rocketActive = false;
                rocketTimer.restart();
            }
        }
    }


} //end of update


void MosquitorBoss::render() {
    beginDraw();
    window->draw(bgView);
    
    if (!mosquitorItself.isDestroyed() || !mosquitorItself.isExplosionComplete()) {
        window->draw(mosquitorItself);
    }

    //Draw health bar only if boss isn't destroyed
    if (!mosquitorItself.isDestroyed()) {
        window->draw(healthBarBackground);
        window->draw(healthBar);
    }

    window->draw(gunShow);
    
    if (rocketActive) { window->draw(rocket); }
    window->draw(gunCursor);
}

void MosquitorBoss::checkScreenBounds() {}


//resets everything back to normal
void MosquitorBoss::resetPositions()
{
   
    gameWin = false;
    clicksLeft = BOSS_HEALTH;
    shootingEnabled = true;

    //Reset Mosquitor completely - including explosion states
    MosquitorText.loadFromFile("gfx/Mosquitor.png");
    mosquitorItself.setTexture(&MosquitorText);
    mosquitorItself.reset();  //Make sure this resets all animation states
    mosquitorItself.setPosition(50, 50);
    mosquitorItself.setFillColor(sf::Color::White);
    mosquitorItself.setSize(sf::Vector2f(256, 256));
    mosquitorItself.setCollisionBox(0, 0, 256, 256);
    

    //Reset Rockets
    rocketActive = false;
    rocketHits = 0;
    rocket.reset();
    rocketTimer.restart();
    rocket.setShouldLoseLife(false);
    rocketCoolDown = 3.0;

    //Reset hit flash timer
    hitFlashTimer.restart();

    //Reset health bar
    healthBar.setSize(healthBarSize);
    healthBar.setFillColor(sf::Color::Green);

    //Reset background position
    bgView.setPosition(0, 0);

    
    if (levelRef) {
        levelRef->setWonGame(false);
        levelRef->setContinueCurtain(true);
    }

    bossStartTimer.restart();
    bossStarted = false;
    gameplayStarted = false;
    rocketSpawnDelayed = true;
    rocketSpawnDelayTimer.restart();

    //std::cout << "Boss reset complete: "
       // << "Health: " << clicksLeft << "/" << BOSS_HEALTH << "\n";

}


void MosquitorBoss::forceBossReset() {
    resetPositions();
    isResetting = false;
}



void MosquitorBoss::increaseDifficulty() 
{
    
    BOSS_HEALTH = BOSS_HEALTH + 10;
    rocketHP = rocketHP + 2;

}


bool MosquitorBoss::getWon() {
    return gameWin;  
}

bool MosquitorBoss::shouldReset() const {
    return mosquitorItself.isExplosionComplete() &&
        hitFlashTimer.getElapsedTime().asSeconds() > 1.0f;
}

void MosquitorBoss::triggerWinState() {
    if (levelRef) {
        levelRef->setContinueCurtain(true);
        levelRef->setWonGame(true);
    }
}

void MosquitorBoss::resetRocketTimer() {
    rocketTimer.restart();
    rocketActive = false;
}
