#pragma once
#include "bg.h"
#include "Framework/BaseLevel.h"
#include <SFML/Graphics.hpp>
class EndScreenLevel :
    public BaseLevel
{
public:
    EndScreenLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud);
    EndScreenLevel();
    ~EndScreenLevel();
    void render();
    void update(float dt) override;
    void handleInput(float dt) override;
    void setVictory(bool isWin);
    void setLives(int newLives);
    void setScore(int newScore);
private:
    int gameLives = -1;
    int gameScore = -1;
    Bg bg;
    sf::Texture victoryScreen;
    sf::Texture gameOverScreen;
    sf::Texture loseScreen;
    bool victory = false;
    AudioManager bgm;
    bool firstLoop = true;
    sf::Text lives;
    sf::Text score;
    sf::Font font;

};

