#pragma once
#include "entity.hpp"
#include <SFML/System.hpp>

class Fish : public Entity
{
public:
	Fish();
	void update(float dt) override;

private:
	sf::Vector2f _fish_velocity = { 60.f, 60.f };
};

// Output from a steering behaviour.
struct SteeringOutput
{
    // Direction of travel.
    sf::Vector2f direction;
    // Rotation of travel.
    float rotation;
};

struct SteeringBehaviours {
    static SteeringOutput flee(const sf::Vector2f&, const sf::Vector2f&);
};

class SteeringComponent : public Component {
protected:
    Entity* _hook;
    float _max_speed;
    bool valid_move(const sf::Vector2f&) const;
public:
    void update(const float&) override;
    void move(const sf::Vector2f&);
    void move(float x, float y);
    void render() override {}
    explicit SteeringComponent(Entity* fish, Entity* hook, float _max_speed);
};