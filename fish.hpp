#pragma once
#include "entity.hpp"

class Fish : public Entity
{
public:
	Fish();
	void update(float dt) override;

private:
	sf::Vector2f _fish_velocity = { 60.f, 60.f };
};
