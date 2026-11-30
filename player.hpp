#pragma once
#include "entity.hpp"

//Player does nothing currently just exists to test, will add code to enter cast within player.hpp and player.cpp

class Player : public Entity
{
public:
	Player();
	void EnterCast(float dt);

private:

	bool _in_cast = false;
	float _bite_time = 0;
};