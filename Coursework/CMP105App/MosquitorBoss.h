#pragma once
#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/Input.h"
#include "Framework/GameObject.h"
#include "Bg.h"
#include "Framework/AudioManager.h"
#include "PlayerPaddle.h"
#include "Mosquitor.h"
#include "GunPOV.h"
#include "Rocket.h"
#include "Level.h"

class Level;

class MosquitorBoss : public BaseLevel
{
public:
    MosquitorBoss(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud, Level* level);
    ~MosquitorBoss();

    void handleInput(float dt) override;
    void update(float dt) override;
    void render() override;

    bool getWon();
    void resetPositions();
    void forceBossReset();
    void increaseDifficulty();
    void triggerWinState();

    bool shouldReset() const;
    bool shouldTransition() const { return explosionCompleted && explosionEndTimer.getElapsedTime().asSeconds() >= 3.0f; }
    bool isBossDefeated() const { return gameWin; }

    Level* getLevelRef() { return levelRef; }
    void setLevelRef(Level* level) { levelRef = level; }
    void resetRocketTimer();

private:
    void checkScreenBounds();

    //Game objects
    Mosquitor mosquitorItself;
    GunPOV gunShow;
    Rocket rocket;
    Bg bgView;
    GameObject gunCursor;

    //Health system
    int BOSS_HEALTH = 200;
    int clicksLeft;
    int rocketHP = 10;
    int rocketHits;

    //Visual elements
    sf::RectangleShape healthBarBackground;
    sf::RectangleShape healthBar;
    const sf::Vector2f healthBarSize = sf::Vector2f(400, 30);

    //Textures
    sf::Texture MosquitorText;
    sf::Texture GunTexture;
    sf::Texture backgroundTexture;
    sf::Texture rocketText;
    sf::Texture cursorTexture;

    //Timers
    sf::Clock hitFlashTimer;
    sf::Clock resetTimer;
    sf::Clock explosionCompleteTimer;
    sf::Clock explosionEndTimer;
    sf::Clock explosionTimer;
    sf::Clock rocketTimer;
    sf::Clock bossStartTimer;
    sf::Clock rocketSpawnDelayTimer;

    //Game state
    bool gameWin = false;
    bool rocketActive = false;
    bool shootingEnabled = true;
    bool explosionCompleted = false;
    bool resetTriggered = false;
    bool waitingForReset = false;
    bool isResetting = false;
    bool explosionStarted = false;
    bool readyToReset = false;
    bool bossStarted = false;
    bool gameplayStarted = false;
    bool rocketSpawnDelayed = true;

    //Constants
    const float resetDelay = 1.0f;
    float SpeedIncrease = 0.0f;
    float rocketCoolDown = 2.0f;
    float bossStartDelay = 3.0f;  
    
    


    //References
    Level* levelRef;
};