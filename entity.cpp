#include "entity.hpp"

void Entity::set_position(const sf::Vector2f& pos) 
{
	_position = pos;
	_sprite.setPosition(_position);
}

const sf::Vector2f& Entity::get_postion() const
{
	return _position;
}

void Entity::render(sf::RenderWindow& window)
{
	window.draw(_sprite);
}

void Entity::move(const sf::Vector2f& pos) { _position += pos; }