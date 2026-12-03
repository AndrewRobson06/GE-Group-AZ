#include "entity.hpp"

//Entity::Entity(std::unique_ptr<_sprite> s){ : _sprite(std::move(s)) {}

void Entity::set_position(const sf::Vector2f& pos) 
{
	_position = pos;
	_sprite.setPosition(_position);
}

const sf::Vector2f& Entity::get_position() const
{
	return _position;
}

void Entity::render(sf::RenderWindow& window)
{
	window.draw(_sprite);
}

void Entity::move(const sf::Vector2f& pos)
{
	_position += pos;
	_sprite.setPosition(_position);
}

Component::~Component()
{
}

Component::Component(Entity* const p) : _parent(p), _for_deletion(false) {}