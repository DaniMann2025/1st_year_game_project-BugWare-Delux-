#include "bugPongLevel.h"


//Constructor
bugPongLevel::bugPongLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud){

    // Initialize BaseLevel members
    window = hwnd;
    input = in;
    gameState = gs;
    audio = aud;

    //playerPad

    playerPadImage.loadFromFile("gfx/PlayerPaddleBug.png");

    playerPad.setTexture(&playerPadImage);
    playerPad.setInput(input);
    playerPad.setSize(sf::Vector2f(64, 128));
    playerPad.setCollisionBox(0, 0, 64, 128);
    playerPad.setPosition(100, 400);

    //Ball code
    ballTexture.loadFromFile("gfx/LadyBug.png");

    ball.setTexture(&ballTexture);
    ball.setRadius(16);
    ball.setPosition(200, 400);

    //Obstacle
    ObstacleTexture.loadFromFile("gfx/obstacleBlock.png");

    for (int i = 0; i < 3; i++) {
        Obstacle[i].setTexture(&ObstacleTexture);
        Obstacle[i].setSize(sf::Vector2f(128, 128));
        Obstacle[i].setCollisionBox(0, 0, 128, 128);
        Obstacle[i].setPosition(600 + rand() % 400, rand() % 1000);
    }

    

    //background
    bgTexture.loadFromFile("gfx/caveBackground.png");
    bgView.setTexture(&bgTexture);
    bgView.setSize(sf::Vector2f(window->getSize().x, window->getSize().y));
    bgView.setPosition(0, 0);
    bgView.setWindow(window);

    gameWin = true;
}

bugPongLevel::~bugPongLevel(){

}

void bugPongLevel::handleInput(float dt) {
    
    playerPad.handleInput(dt);

    // Move the ball with velocity
    ball.move(ballDirection * dt);
}



//This is used to check the collision for the ball and the player paddle or Obstacle
//bool ballCheckBounce(const sf::CircleShape& ball, const GameObject& paddle, const GameObject& obstacle);

// In bugPongLevel.cpp
bool bugPongLevel::ballCheckBounce(const sf::CircleShape& ball, const GameObject& paddle, const GameObject& obstacle) {
    sf::FloatRect ballBounds = ball.getGlobalBounds();
    sf::FloatRect paddleBounds = paddle.getGlobalBounds();
    sf::FloatRect obstacleBounds = obstacle.getGlobalBounds();

    // Check paddle collision
    if (ballBounds.intersects(paddleBounds)) {
        // Calculate bounce angle based on where ball hits paddle
        float hitPosition = (ball.getPosition().y - paddle.getPosition().y) / paddle.getSize().y;
        ballDirection.y = BALL_VELOCITY * (hitPosition - 0.5f); // More dynamic bounce
        ballDirection.x = abs(ballDirection.x); // Ensure it bounces right
        audio->playSoundbyName("smack");
        return true;
    }

    // Check obstacle collision
    if (ballBounds.intersects(obstacleBounds)) {
        // Simple bounce off obstacle
        ballDirection.x *= -1;
        ballDirection.y *= -1;
        audio->playSoundbyName("smack");
        return true;
    }

    return false;
}



//This checks collision between the ball and the screen bounds
void bugPongLevel::checkScreenBounds() {
    sf::Vector2f ballPos = ball.getPosition();
    float ballRadius = ball.getRadius();
    sf::Vector2u windowSize = window->getSize();

    // Right wall bounce
    if (ballPos.x >= windowSize.x - ballRadius * 2) {
        ballDirection.x *= -1;
        audio->playSoundbyName("smack");
    }

    // Left wall 
    if (ballPos.x + ballRadius <= 0) {  // More precise check
       
        ballDirection = sf::Vector2f(0, 0);
        if (gameWin) {
            audio->playSoundbyName("splat");
            gameWin = false;
        }
    }

    if (ballPos.x + ballRadius == 0) { audio->playSoundbyName("splat"); }

    // Top/Bottom bounce
    if (ballPos.y <= 0 || ballPos.y >= windowSize.y - ballRadius * 2) {
        ballDirection.y *= -1;
        audio->playSoundbyName("smack");
    }
}


void bugPongLevel::resetPositions() 
{
    gameWin = true;
    ball.setPosition(200, 400);

    //This is forces the X velocity of the ball to always become positive instead of negative using absolute value 
    ballDirection = sf::Vector2f(abs(BALL_VELOCITY), BALL_VELOCITY);

    
}


//Difficulty increase
void bugPongLevel::increaseDifficulty() {
    
    BALL_VELOCITY += 100.f;
    ballDirection = sf::Vector2f(BALL_VELOCITY, BALL_VELOCITY);

    for (int i = 0; i < 3; i++) {
        Obstacle[i].setPosition(600 + rand() % 400, rand() % 1000);
    }
}


void bugPongLevel::update(float dt) {
    playerPad.update(dt);

    //std::cout << ball.getPosition().x << " " << ball.getPosition().y << std::endl;
    //std::cout << gameWin << std::endl;


   

    //Check the collisions
    // In update()
    for (int i = 0; i < 3; i++) {
        if (ballCheckBounce(ball, playerPad, Obstacle[i])) {
            break; // Stop after first collision
        }
    }

    checkScreenBounds();

    // Keep player paddle in bounds
    sf::Vector2f playerPos = playerPad.getPosition();
    sf::Vector2f playerSize = playerPad.getSize();
    sf::Vector2u windowSize = window->getSize();

    if (playerPos.y < 0) {
        playerPad.setPosition(playerPos.x, 0);
       
    }
    if (playerPos.y + playerSize.y > windowSize.y) {
        playerPad.setPosition(playerPos.x, windowSize.y - playerSize.y);
        
    }

    

}

void bugPongLevel::render() {
    beginDraw();
    window->draw(bgView);
    window->draw(playerPad);

    
    window->draw(ball);
    
  
    for (int i = 0; i < 3; i++) {
        window->draw(Obstacle[i]);
    }
        
}

bool bugPongLevel::getWon() {

    if (gameWin) {
        resetPositions();
        return true;
    }
    else {
        resetPositions();
        return false;
    }
}