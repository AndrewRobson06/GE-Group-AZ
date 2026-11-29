#pragma once
#include <SFML/Graphics.hpp>

class Entity {
public:
	virtual ~Entity() = default;
	virtual void update(float dt) {}
	virtual void render(sf::RenderWindow& window);

	void set_position(const sf::Vector2& pos);
	const sf::Vector2& get_postion() const;

protected:
	sf::Sprite _sprite;
	sf::Vector2 _postion;
};