#include "entity.hpp"

void Entity::set_position(const sf::Vector2& pos) 
{
	_position = pos;
	_sprite.setPosition(_position);
}

const sf::Vector2& Entity::get_postion() const
{
	return _position;
}

void Entity::render(sf::RenderWindow& window)
{
	window.draw(_sprite);
}