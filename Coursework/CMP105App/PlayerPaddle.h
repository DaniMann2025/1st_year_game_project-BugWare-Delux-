#pragma once
#include <SFML/Graphics.hpp>
#include "Framework/Input.h"
#include "Framework/GameObject.h"
#include <string>
#include <iostream>
#include "Framework/AudioManager.h"
#include "Framework/Animation.h"

class PlayerPaddle : public GameObject
{
public:

	PlayerPaddle();
	~PlayerPaddle();

	void handleInput(float dt);
	void update(float dt);

private:

	Animation walk;


};

