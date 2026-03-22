
#pragma once
#include "Spacebar.h"


class EndlessMode : public BaseLevel {

public:

	EndlessMode();
	~EndlessMode();

	void updateDifficulty();

private:

	int& score;
};

