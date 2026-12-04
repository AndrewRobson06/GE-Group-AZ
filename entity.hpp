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

class Component {
public:
	Component() = delete;
	bool is_for_deletion() const;
	virtual void update(const float& dt) = 0;
	virtual void render() = 0;
	virtual ~Component();
protected:
	Entity* const _parent;
	bool _for_deletion; // should be removed
	explicit Component(Entity* const p);
};