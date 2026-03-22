#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"

class bugChasePlayer : public GameObject {
public:
	bugChasePlayer();
	~bugChasePlayer();

	void handleInput(float dt);
	void update(float dt) override;

protected:
	Animation walk;
};
