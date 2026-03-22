#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"


class MosquitorBoss;

class Mosquitor : public GameObject
{
public:
	Mosquitor();
	

	void update(float dt);
	void Destroyed();
	bool isDestroyed() const { return destroyed; } //Getter for destroyed state
	bool isExplosionComplete() const;
	void reset();

private:
	Animation mosqAnimate;
	Animation destroyedAnimate;
	bool destroyed = false;
	bool explosionComplete = false;
	bool exploding;
	bool currentFrame = 0;
	bool animationTimer = 0;
};

