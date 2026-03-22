#pragma once
#include "Framework/GameObject.h"
class Bg :
	public GameObject {
public:
	void curtainR(float dt);
	void curtainL(float dt);
};