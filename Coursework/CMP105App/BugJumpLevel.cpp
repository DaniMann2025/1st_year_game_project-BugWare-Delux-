#include "BugJumpLevel.h"

BugJumpLevel::BugJumpLevel(sf::RenderWindow* hwnd, Input* in, GameState* gs, AudioManager* aud)
{
    window = hwnd;
    input = in;
    gameState = gs;
    audio = aud;

    // initialise game objects
    sf::Image PlayerTextureMask, beejazzMask, doTextMask, hoppermask;

    //player

    PlayerTextureMask.loadFromFile("gfx/leAntMasked.png");
    PlayerTextureMask.createMaskFromColor(sf::Color::Magenta);

    PlayerTexture.loadFromImage(PlayerTextureMask);

    Playershow.setTexture(&PlayerTexture);
    Playershow.setSize(sf::Vector2f(150, 200));
    Playershow.setInput(input);
    Playershow.setPosition(300, 400);
    Playershow.setVelocity(sf::Vector2f(300, 300));
    Playershow.setCollisionBox(sf::FloatRect(50, 0, 100, 200));

    //bee
    beejazzMask.loadFromFile("gfx/bee.png");
    beejazzMask.createMaskFromColor(sf::Color::Magenta);

    beejazz.loadFromImage(beejazzMask);

    BeeMovieBee.setTexture(&beejazz);
    BeeMovieBee.setSize(sf::Vector2f(200, 200));
    BeeMovieBee.setPosition(1000, 150);
    BeeMovieBee.setVelocity(-25, 0);
    BeeMovieBee.setCollisionBox(sf::FloatRect(50, 0, 100, 150));

    //grasshopper
    hoppermask.loadFromFile("gfx/grasshopperMasked.png");
    hoppermask.createMaskFromColor(sf::Color::White);

    hopper.loadFromImage(hoppermask);

    GrassHoppa.setTexture(&hopper);
    GrassHoppa.setSize(sf::Vector2f(200, 100));
    GrassHoppa.setPosition(950.0f, 150.0f);
    GrassHoppa.setVelocity(300, 100);
    GrassHoppa.setCollisionBox(sf::FloatRect(0, 0, 200, 100));
    GrassHoppa.setGroundBounds(Ground.getCollisionBox());

    //ground
    GroundRender.loadFromFile("gfx/dirtew.png");
    Ground.setTexture(&GroundRender);
    Ground.setSize(sf::Vector2f(3000, 500));
    Ground.setInput(input);
    Ground.setPosition(0, 600);
    Ground.setCollisionBox(sf::FloatRect(0, 0, 3000, 500));

    //background
    skyRender.loadFromFile("gfx/skyXD.png");
    view.setTexture(&skyRender);
    view.setSize(sf::Vector2f(window->getSize().x, window->getSize().y));
    view.move(100.0f, 0);
    view.setPosition(0, 0);
    view.setWindow(window);

    win = true;
}

BugJumpLevel::~BugJumpLevel()
{
}

// handle user input
void BugJumpLevel::handleInput(float dt)
{
    // Close window on Escape pressed.
    if (input->isKeyDown(sf::Keyboard::Escape))
    {
        window->close();
    }

    Playershow.handleInput(dt, Playershow.getCollisionBox(), Ground.getCollisionBox());
}



// Update game objects 
void BugJumpLevel::update(float dt)
{

    // Update player and ground
    Playershow.update(dt, Playershow.getCollisionBox(), Ground.getCollisionBox());
    Ground.update(dt); //Update Ground
    GrassHoppa.update(dt, GrassHoppa.getCollisionBox(), Ground.getCollisionBox()); //Update GrassHoppa
    BeeMovieBee.update(dt); // Update BeeMovieBee


    //Player pos and size
    sf::Vector2f PlayPos = Playershow.getPosition();
    sf::Vector2f PlaySize = Playershow.getSize();

    bool collide = false;

    // Get BeeMovieBee's position and size
    sf::Vector2f beePos = BeeMovieBee.getPosition();
    sf::Vector2f beeSize = BeeMovieBee.getSize();
    sf::Vector2f beeVelocity = BeeMovieBee.getVelocity();

    // Get window size
    sf::Vector2u windowSize = window->getSize();

    //To stop player from going out of bounds
    if (PlayPos.x <= 0) // Left border
    {
        PlayPos.x = 0; // Clamp position to the left border
        Playershow.move(300.00f * dt, 0);

    }
    else if (PlayPos.x + PlaySize.x >= windowSize.x) // Right border
    {
        PlayPos.x = windowSize.x - PlaySize.x; // Clamp position to the right border
        Playershow.move(-300.00f * dt, 0);
    }



    // Check for left or right border collisions
    if (beePos.x <= 0) // Left border
    {
        beePos.x = 0; // Clamp position to the left border

        BeeMovieBee.setPosition(1000, 150);
        beeVelocity.x = -abs(beeVelocity.x);
    }
    else if (beePos.x + beeSize.x >= windowSize.x)
    {
        //Movement of the bee
        beePos.x = windowSize.x - beeSize.x;
        beeVelocity.x = abs(beeVelocity.x);
    }

    BeeMovieBee.setVelocity(beeVelocity);
    BeeMovieBee.update(dt);




    //Grasshopper
    sf::Vector2f hoppPos = GrassHoppa.getPosition();
    sf::Vector2f hoppSize = GrassHoppa.getSize();

    //To stop player from going out of bounds
    if (hoppPos.x <= 0) // Left border
    {
        // Clamp position to the left border

        GrassHoppa.setPosition(1000, 150);

    }


    if (Collision::checkBoundingBox(&Ground, &GrassHoppa)) {
        GrassHoppa.move(-125.0f, -120.00f);
    }





    // Handle collisions with other objects
    if (Collision::checkBoundingBox(&Playershow, &Ground))
    {
        Playershow.collisionResponse(NULL);
        Ground.collisionResponse(NULL);
    }

    if (Collision::checkBoundingBox(&GrassHoppa, &Ground))
    {
        GrassHoppa.collisionResponse(NULL);
        Ground.collisionResponse(NULL);
    }


    //when player touches grass hopper or bee
    if (Collision::checkBoundingBox(&Playershow, &GrassHoppa) || Collision::checkBoundingBox(&Playershow, &BeeMovieBee))
    {

        Playershow.collisionResponse(NULL);
        GrassHoppa.collisionResponse(NULL);
        BeeMovieBee.collisionResponse(NULL);

        Playershow.setVelocity(0, 0);
        collide = true;
        if (win) {
            audio->playSoundbyName("splat");
            win = false;
        }

    }

    if (beePos.x <= 0) // Left border
    {
        BeeMovieBee.setPosition(1000, 150);
    }

}

// Render level
void BugJumpLevel::render()
{
    beginDraw();

    window->draw(view);
    window->draw(Ground);
    window->draw(Playershow);
    window->draw(BeeMovieBee);
    window->draw(GrassHoppa);



}

bool BugJumpLevel::getWin() {
    if (win) {
        restartGame();
        return true;
    }
    else {
        // Only reset if the game was lost
        restartGame();  // Calls resetPositions() and sets won = true
        return false;
    }
}

void BugJumpLevel::restartGame() {
    resetPositions();

    win = true;  // Ensure the win condition resets properly at the start of a new attempt
}

void BugJumpLevel::resetPositions() {
    

    Playershow.setPosition(sf::Vector2f(300, 400));
    Playershow.setVelocity(sf::Vector2f(300, 300));

    GrassHoppa.setPosition(950.0f, 150.0f);
    BeeMovieBee.setPosition(1000, 150);
}