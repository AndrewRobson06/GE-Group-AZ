#pragma once
#include <SFML/Graphics.hpp>

//used to help create entities in the game

class Entity {
public:
	virtual ~Entity() = default;
	virtual void update(float dt) {}
	virtual void render(sf::RenderWindow& window);

	void set_position(const sf::Vector2f& pos);
	const sf::Vector2f& get_position() const;

	void move(const sf::Vector2f& pos);

protected:
	sf::Sprite _sprite;
	sf::Vector2f _position;
};