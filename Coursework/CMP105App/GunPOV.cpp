#include "GunPOV.h"
using namespace std;
#include <iostream>

GunPOV::GunPOV()
{
    shoot.addFrame(sf::IntRect(0, 159, 256, 159));
    shoot.addFrame(sf::IntRect(0, 318, 256, 159));
    setTextureRect(sf::IntRect(0, 0, 256, 159));

    shoot.setFrameSpeed(.01f / 10.f);
}

GunPOV::~GunPOV() {}


void GunPOV::handleInput(float dt) {

    if (input->isLeftMouseDown() || input->isRightMouseDown()) {
        shoot.animate(dt);
        setTextureRect(shoot.getCurrentFrame());

    }
    else {
        setTextureRect(sf::IntRect(0, 0, 256, 159));
    }

}

void GunPOV::update(float dt) {}






