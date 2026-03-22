#include "BugChaseEnemy.h"


bugChaseEnemy::bugChaseEnemy()
{

}


bugChaseEnemy::bugChaseEnemy(std::string type, int Espeed) {
	enemyType = type;
	enemySpeed = Espeed;
}



void bugChaseEnemy::update(float dt)
{

}

bugChaseEnemy::~bugChaseEnemy()
{
	//enemy stats

};






class centipede : public bugChaseEnemy {
	// centipede goes around the place
};

class EnemyFactory {

public:
	static bugChaseEnemy* CreateEnemy(string enemytype) {

		if (enemytype == "spider") return new spider();
		else if (enemytype == "centipede") return new centipede();
		else nullptr;

	}
};