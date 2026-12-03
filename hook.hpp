#pragma once
#include "entity.hpp"

class Hook : public Entity
{
public:

	Hook();
	void update(float dt) override;

private:
	sf::Vector2f _hook_velocity = { 60.f, 60.f };
	sf::Keyboard::Key _controls[4];
};
