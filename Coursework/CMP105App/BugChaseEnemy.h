
#pragma once
#include "Framework/GameObject.h"

#include "Level.h"

using namespace std;

class bugChaseEnemy : public GameObject {

public:
	bugChaseEnemy();
	~bugChaseEnemy();

	void update(float dt) override;

	string enemyType;
	int enemySpeed;

	bugChaseEnemy(std::string enemyType, int enemySpeed);


protected:


};

class spider : public bugChaseEnemy {
	// spider slowly approaches the bugs
public:



};
