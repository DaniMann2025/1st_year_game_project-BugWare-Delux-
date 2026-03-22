#pragma once
#include "Framework/GameObject.h"
#include "Framework/Animation.h"
class Glitchbug :
	public GameObject {
public:
	Glitchbug();
	~Glitchbug();
	void Scuttle(float dt);
	int glitchbugX;
	int glitchbugY;
	bool dead;
protected:
	Animation walk;
};

