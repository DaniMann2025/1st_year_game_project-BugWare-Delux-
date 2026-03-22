// Main
// Entry point of the application.
// Handles window creation and window events.
// Contains the game loop, updates input class and contains the level objects.
// @author Paul Robertson

#include <iostream>
#include <SFML/Graphics.hpp>
#include "Framework/BaseLevel.h"
#include "Framework/AudioManager.h"
#include "Framework/GameState.h"
#include "Level.h"
#include "FireflyLevel.h"
#include "Menu.h"
#include "GlitchbugLevel.h"
#include "Taxes.h"
#include "EndScreenLevel.h"
#include "SpiderLevel.h"
#include "BeeLevel.h"
#include "FlappyMothLevel.h"
#include "Slasher.h"
#include "JakeMicrogames.h"
#include "Spacebar.h"
#include "Pray.h"
#include "Invasion.h"
#include "bg.h"
#include "BugJumpLevel.h"
#include "BugChaseLevel.h"
#include "bugPongLevel.h"
#include "MosquitorBoss.h"

void windowProcess(sf::RenderWindow* window, Input* in)
{
	// Handle window events.
	sf::Event event;
	while (window->pollEvent(event))
	{
		switch (event.type)
		{
		case sf::Event::Closed:
			window->close();
			break;
		case sf::Event::Resized:
			window->setView(sf::View(sf::FloatRect(0.f, 0.f, (float)event.size.width, (float)event.size.height)));
			break;
		case sf::Event::KeyPressed:
			// update input class
			in->setKeyDown(event.key.code);
			break;
		case sf::Event::KeyReleased:
			//update input class
			in->setKeyUp(event.key.code);
			break;
		case sf::Event::MouseMoved:
			//update input class
			in->setMousePosition(event.mouseMove.x, event.mouseMove.y);
			break;
		case sf::Event::MouseButtonPressed:
			if (event.mouseButton.button == sf::Mouse::Left)
			{
				//update input class
				in->setLeftMouse(Input::MouseState::PRESSED);
			}
			else if (event.mouseButton.button == sf::Mouse::Right)
			{
				in->setRightMouse(Input::MouseState::PRESSED);
			}
			break;
		case sf::Event::MouseButtonReleased:
			if (event.mouseButton.button == sf::Mouse::Left)
			{
				//update input class
				in->setLeftMouse(Input::MouseState::UP);
			}
			else if (event.mouseButton.button == sf::Mouse::Right)
			{
				in->setRightMouse(Input::MouseState::UP);
			}
			break;
		default:
			// don't handle other events
			break;
		}
	}
}

int main()
{
	//Create the window
	sf::RenderWindow window(sf::VideoMode(1200, 900), "BugWare!");

	// Initialise input and level objects.
	AudioManager audioManager;
	Input input;
	GameState gameState;

	Menu menu(&window, &input, &gameState, &audioManager);
	Level level(&window, &input, &gameState, &audioManager, &menu);
	level.render(); 


	FireflyLevel fireflyLevel(&window, &input, &gameState, &audioManager);
	GlitchbugLevel glitchbugLevel(&window, &input, &gameState, &audioManager);
	Taxes taxes(&window, &input, &gameState, &audioManager);
	EndScreenLevel endScreenLevel(&window, &input, &gameState, &audioManager);
	SpiderLevel spiderLevel(&window, &input, &gameState, &audioManager);
	BeeLevel beeLevel(&window, &input, &gameState, &audioManager);
	FlappyMothLevel mothLevel(&window, &input, &gameState, &audioManager);
	Slasher slasher(&window, &input, &gameState, &audioManager);
	JakeMicrogames jakeMicrogames(&window, &input, &gameState, &audioManager);
	Spacebar spacebar(&window, &input, &gameState, &audioManager);
	Pray pray(&window, &input, &gameState, &audioManager);
	Invasion invasion(&window, &input, &gameState, &audioManager);
	BugJumpLevel bugJump(&window, &input, &gameState, &audioManager);
	bugChaseLevel bugChase(&window, &input, &gameState, &audioManager);
	bugPongLevel bugPong(&window, &input, &gameState, &audioManager);
	MosquitorBoss OhNoMosquitor(&window, &input, &gameState, &audioManager, &level);
	
	level.setMosquitorBoss(&OhNoMosquitor);  // Connect the boss to the level

	level.SetSpacebar(&spacebar);

	level.setLoad();

	bool finishedCurtain = false;
	bool firstLoop = true;
	int finalScore = -2;

	// Initialise objects for delta time
	sf::Clock clock;
	float deltaTime;

	// Game Loop
	while (window.isOpen())
	{
		//Process window events
		windowProcess(&window, &input);

		// Calculate delta time. How much time has passed 
		// since it was last calculated (in seconds) and restart the clock.
		deltaTime = clock.restart().asSeconds();


		//if the player has lost all 4 lives, take them to the game over screen
		if (level.getLives() == 0) {
			level.setGameOver(true);
		}

		//menu object contains the minigame selector variable, use it's getters and setters to access it
		
		//handleInput
		switch (menu.getMinigame()) {
		default: endScreenLevel.handleInput(deltaTime); break;
		case -1: menu.handleInput(deltaTime);//starting menu
			if (menu.getCurtain()) {
				level.setCurtain(false);
				level.curtainCall(deltaTime);
			}
				break;
		case 0: if (level.getAntWalk()) {
			fireflyLevel.handleInput(deltaTime);
		} break;// Firefly
		case 1: if (level.getAntWalk()) {
			glitchbugLevel.handleInput(deltaTime);
		} break;// Glitchbug
		case 2: if (level.getAntWalk()) {
			spiderLevel.handleInput(deltaTime);
		} break; // Spider
		case 3: if (level.getAntWalk()) {
			mothLevel.handleInput(deltaTime);
		} break; // Flappy Moth
		case 4: if (level.getAntWalk()) {
			beeLevel.handleInput(deltaTime);
		} break;// Hive Defense
		case 5: if (level.getAntWalk()) {
			slasher.handleInput(deltaTime);
		}break; //Slasher
		case 6: if (level.getAntWalk()) {
			taxes.handleInput(deltaTime);
		} break; //Taxes
		case 7: if (level.getAntWalk()) {
			jakeMicrogames.handleInput(deltaTime);
		} break; // Spell Bug
		case 8: if (level.getAntWalk()) {
			spacebar.handleInput(deltaTime);
		} break; // Spacebar 1 times
		case 9: if (level.getAntWalk()) {
			pray.handleInput(deltaTime);
		} break; //Pray 
		case 10: if (level.getAntWalk()) {
			invasion.handleInput(deltaTime);
		} break; //invasion
		case 11: if (level.getAntWalk()) {
			bugJump.handleInput(deltaTime);
		} break; //bugJump
		case 12: if (level.getAntWalk()) {
			bugChase.handleInput(deltaTime);
		} break; // bugChase
		case 13: if (level.getAntWalk()) {
			bugPong.handleInput(deltaTime);
		} break; // bugPong
		case 14: if (level.getAntWalk()) {
			OhNoMosquitor.handleInput(deltaTime);
		} break; // OhNoMosquitor
		}

		//update
		if ((level.getTimeUp() || level.getContinueCurtain()==true) && menu.getMinigame() != -1) {
			//std::cout << "timeup\n";
			level.setContinueCurtain(true);
			level.setCurtain(false);

			level.setTempScore(level.getScore());//This is here to make the difficulty increase using the setters (IMPORTANT FOR ENDLESS)

			finishedCurtain = level.curtainCall(deltaTime);

		}

		level.update(deltaTime);//level update is outside of switch because it functions for all minigames
		switch (menu.getMinigame()) {
		default:
			endScreenLevel.setLives(level.getLives());
			endScreenLevel.setScore(level.getScore());
			if (level.getLives() > 0) {
			endScreenLevel.setVictory(true);
			level.setInstructionText("You Win!");
			level.setControlText("");
			
		}
			   else {
			endScreenLevel.setVictory(false);
			level.setInstructionText("Game Over!");
			level.setControlText("");
		}
			   level.setCurtainReset(true);
			   level.setAntWalk(false);
			   level.setAntDraw(false);
			   level.setGameOver(true);
			   endScreenLevel.update(deltaTime);

			   break;
		case -1: menu.update(deltaTime);
			break;
		case 0: 
			level.setInstructionText("Match!");
			level.setControlText("[Left Click]");

			fireflyLevel.update(deltaTime); // Firefly
			if (firstLoop == false && level.getTimeUp() == false) {
				firstLoop = true;
			}

			if (level.getTimeUp() == true && fireflyLevel.getWon() == false && firstLoop == true) {
				firstLoop = false;
				level.loseLife(deltaTime);
			}
			if (level.getTimeUp()) {
				firstLoop = false;
			}
		
				break;
			case 1: 
				level.setInstructionText("Debug!");
				level.setControlText("[Left Click]");

					glitchbugLevel.update(deltaTime);// Glitchbug
					if (firstLoop == false && level.getTimeUp() == false) {
						firstLoop = true;
					}
					if (level.getTimeUp() == true && glitchbugLevel.getWon() == false && firstLoop == true) {
						level.loseLife(deltaTime);
					}
					if (level.getTimeUp()) {
						firstLoop = false;
					}
				
				break;
			case 2: 
				level.setInstructionText("Eat!");
				level.setControlText("W, A, S, D");

					spiderLevel.update(deltaTime);// Spider
					if (firstLoop == false && level.getTimeUp() == false) {
						firstLoop = true;
					}
					if (level.getTimeUp() == true && spiderLevel.isWin() == false && firstLoop == true) {
						level.loseLife(deltaTime);
					}
					if (level.getTimeUp()) {
						firstLoop = false;
					}
				
				break;
			case 3: //Flappy Moth
				level.setInstructionText("STAY IN MOON");
				level.setControlText("[Space]");
				if (level.getAntWalk()) {
					mothLevel.update(deltaTime);


					if (firstLoop == false && level.getTimeUp() == false) {
						firstLoop = true;
					}

					if (level.getTimeUp() == true && mothLevel.getWon() == false && firstLoop == true) {
						level.loseLife(deltaTime);
					}
					if (level.getTimeUp()) {
						firstLoop = false;
					}
				}
				break;

			case 4:
				level.setInstructionText("Defend!");
				level.setControlText("W, S, [Space]");

				beeLevel.update(deltaTime); // Hive Defense
				if (firstLoop == false && level.getTimeUp() == false) {
					firstLoop = true;
				}
				if (level.getTimeUp() == true && beeLevel.isWin() == false && firstLoop == true) {
					level.loseLife(deltaTime);
				}
				if (level.getTimeUp()) {
					firstLoop = false;
				}
			
				break;


			case 5:
				level.setInstructionText("Slash!");
				level.setControlText("Mouse left, Mouse Right");

				slasher.update(deltaTime); // Slash
				if (firstLoop == false && level.getTimeUp() == false) {
					firstLoop = true;
				}
				if (level.getTimeUp() == true && slasher.getWon() == false && firstLoop == true) {
					level.loseLife(deltaTime);
				}
				if (level.getTimeUp()) {
					firstLoop = false;
				}
			
				break;
			case 6: 
				level.setInstructionText("Evade!");
				level.setControlText("A, D");

				taxes.update(deltaTime);//tax evasion catarpillar
				if (firstLoop == false && level.getTimeUp() == false) {
					firstLoop = true;
				}

				if (level.getTimeUp() == true && taxes.getWin() == false && firstLoop == true) {
					level.loseLife(deltaTime);
				}

				if (level.getTimeUp()) {
					firstLoop = false;

				}
			
				break;
			case 7: 
				level.setInstructionText("Hold Bug!");
				level.setControlText("Keyboard [b,u,g]");

				jakeMicrogames.update(deltaTime);//Spell bug
				if (firstLoop == false && level.getTimeUp() == false) {
					firstLoop = true;
				}

				if (level.getTimeUp() == true && jakeMicrogames.getWin() == false && firstLoop == true) {
					level.loseLife(deltaTime);
				}

				if (level.getTimeUp()) {
					firstLoop = false;

				}
			
				break;

			case 8: 
				level.setInstructionText("Mash!");
				level.setControlText("[Space]");

				spacebar.update(deltaTime);//Spacebar
				if (firstLoop == false && level.getTimeUp() == false) {

					firstLoop = true;
				}

				if (level.getTimeUp() == true && spacebar.getWin() == false && firstLoop == true) {
					level.loseLife(deltaTime);
				}

				if (level.getTimeUp()) {
					firstLoop = false;

				}
			
				break;
			case 9:
				level.setInstructionText("Pray!");
				level.setControlText("Keyboard");

				pray.update(deltaTime);
				if (firstLoop == false && level.getTimeUp() == false) {
					firstLoop = true;
				}

				if (level.getTimeUp() == true && pray.getWon() == false && firstLoop == true) {
					level.loseLife(deltaTime);
				}

				if (level.getTimeUp()) {
					firstLoop = false;

				}

				break;
			case 10:
				level.setInstructionText("Invade");
				level.setControlText("Left mouse");

				invasion.update(deltaTime);
				if (firstLoop == false && level.getTimeUp() == false) {
					firstLoop = true;
				}

				if (level.getTimeUp() == true && invasion.getWon() == false && firstLoop == true) {
					level.loseLife(deltaTime);
				}

				if (level.getTimeUp()) {
					firstLoop = false;

				}

				break;
			case 11:
				level.setInstructionText("Jump!");
				level.setControlText("A,D,Space");

				bugJump.update(deltaTime);
				if (firstLoop == false && level.getTimeUp() == false) {
					firstLoop = true;
				}

				if (level.getTimeUp() == true && bugJump.getWin() == false && firstLoop == true) {
					level.loseLife(deltaTime);
				}

				if (level.getTimeUp()) {
					firstLoop = false;

				}

				break;
			case 12:
				level.setInstructionText("Run!");
				level.setControlText("W,A,S,D");
				bugChase.update(deltaTime);
				if (firstLoop == false && level.getTimeUp() == false) {
					firstLoop = true;
				}

				if (level.getTimeUp() == true && bugChase.getWon() == false && firstLoop == true) {
					level.loseLife(deltaTime);
				}

				if (level.getTimeUp()) {
					firstLoop = false;


				}


				break;
			case 13:
				level.setInstructionText("Pong it away!");
				level.setControlText("W,S");
				bugPong.update(deltaTime);
				if (firstLoop == false && level.getTimeUp() == false) {
					firstLoop = true;
				}

				if (level.getTimeUp() == true && bugPong.getWon() == false && firstLoop == true) {
					level.loseLife(deltaTime);
				}

				if (level.getTimeUp()) {
					firstLoop = false;


				}


				break;
			case 14:
				level.setInstructionText("MOSQUITOR!");
				level.setControlText("Left Click n Shoot em DOWN");
				OhNoMosquitor.update(deltaTime);
				if (firstLoop == false && level.getTimeUp() == false) {
					firstLoop = true;
				}

				if (level.getTimeUp() == true && OhNoMosquitor.getWon() == false && firstLoop == true) {
					level.loseLife(deltaTime);
				}

				if (level.getTimeUp()) {
					firstLoop = false;


				}


				break;
		}
		

		//render
		switch (menu.getMinigame()) {
		default: endScreenLevel.render(); break;//victory/game over screen
			case -1: menu.render(); break;//main menu
			case 0: fireflyLevel.render(); break;// Firefly
			case 1: glitchbugLevel.render(); break;// Glitchbug
			case 2: spiderLevel.render(); break; // Spider
			case 3: mothLevel.render(); break; // Flappy moth
			case 4: beeLevel.render(); break; // Hive Defense
			case 5: slasher.render(); break; // slasher
			case 6: taxes.render(); break;// tax evasion catapillar
			case 7: jakeMicrogames.render(); break;// Spell BUG
			case 8: spacebar.render(); break;// Mash Spacebar
			case 9: pray.render(); break;// pray
			case 10: invasion.render(); break;// Invasion
			case 11: bugJump.render(); break; // bugJump
			case 12: bugChase.render(); break; // bugChase
			case 13: bugPong.render(); break; // bugPong
			case 14: OhNoMosquitor.render(); break; //Mosquitor
		} 

		level.render();

			// Update input class, handle pressed keys
			// Must be done last.

			input.update();

			//This is used in endless mode as it's used for increasing difficulty
			//This if condition will handle the variables for every microgame once the score reaches a certain number
			if ((level.difficultyIncreaseCall() == true) && (level.getScore() % 2 == 0) && (level.getScore() > level.getTempScore()) && (menu.getEndlessMode() == true)) {

				
				glitchbugLevel.increaseDifficulty(); //1
				spiderLevel.increaseDifficulty(); //2
				mothLevel.increaseDifficulty(); //3

				beeLevel.increaseDifficulty(); //
				slasher.increaseDifficulty(); //
				taxes.increaseDifficulty(); //
				spacebar.increaseDifficulty(); //8

				bugChase.increaseDifficulty(); //12
				bugPong.increaseDifficulty(); //13
				OhNoMosquitor.increaseDifficulty(); //14
			}
		}
		
		
		
	}


