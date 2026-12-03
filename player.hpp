#pragma once
#include "entity.hpp"

class Player : public Entity
{
public:
	Player();
	void update(float dt) override;
	void EnterCast(float dt);

	bool go_to_minigame = false;
	bool is_in_cast() const { return _in_cast; }

private:
	bool _in_cast = false;

	//this is used to help stop the player entering a cast imedialty from the chance they hare holding space coming from the main menu
	bool _space_was_pressed = true;

	//about 5 seconds
	//float _bite_time = 5.0f; 
};