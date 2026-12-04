#include "fish.hpp"
#include "game_parameters.hpp"
#include "game_system.hpp"
#include "fish_logic.hpp"
#include "entity.hpp"
#include <iostream>
#include <cmath>
#include <SFML/System.hpp>

Fish::Fish()
{
	_sprite.setTexture(GameSystem::get_fish_sheet());
	_sprite.setTextureRect(Parameters::minigame_fish);
	_sprite.setOrigin(Parameters::tile_size / 2.f, Parameters::tile_size / 2.f);

}

void Fish::update(float dt)
{
    Entity::move(_fish_velocity * dt);

    // check fish collision
    const float fish_x = Entity::_position.x;
    const float fish_y = Entity::_position.y;

    if (fish_y + Parameters::fish_radius > Parameters::game_height) {
        // bottom wall
        _fish_velocity.x *= Parameters::velocity;
        _fish_velocity.y *= -Parameters::velocity;
        Entity::move(sf::Vector2f(0.f, -10.f));
    }
    else if (fish_y - Parameters::fish_radius < 0.f) {
        // top wall
        _fish_velocity.x *= Parameters::velocity;
        _fish_velocity.y *= -Parameters::velocity;
        Entity::move(sf::Vector2f(0.f, 10.f));
    }
    if (fish_x - Parameters::fish_radius < 0.f) {
        // left wall
        _fish_velocity.x *= -Parameters::velocity;
        _fish_velocity.y *= Parameters::velocity;
        Entity::move(sf::Vector2f(10.f, 0.f));
    }
    else if (fish_x + Parameters::fish_radius > Parameters::game_width) {
        // right wall
        _fish_velocity.x *= -Parameters::velocity;
        _fish_velocity.y *= Parameters::velocity;
        Entity::move(sf::Vector2f(-10.f, 0.f));
    }
}

SteeringOutput SteeringBehaviours::flee(const sf::Vector2f& target, const sf::Vector2f& self) {
    auto length = [](const sf::Vector2f& v) -> float {
        return std::sqrt(v.x * v.x + v.y * v.y);
        };

    SteeringOutput steering{};
    steering.direction = self - target;
    //avoiding overlap of 0 on 0 which causes fish to jitter slightly
    if (length(steering.direction) > 0.0001f) {
        steering.direction = steering.direction / length(steering.direction);
    }
    else {
        steering.direction = sf::Vector2f(1.0f, 0.0f);
    }
    
    steering.rotation = 0.0f;
    return steering;
}

void SteeringComponent::update(const float& dt) {

    auto distance = [](const sf::Vector2f& a, const sf::Vector2f& b) -> float {
        return std::sqrt((a.x - b.x) * (a.x - b.x) + (a.y - b.y) * (a.y - b.y));
        };

    // If target (fish) is less than 60 pixels away flee
    if (distance(_parent->get_position(), _hook->get_position()) < 60.0f) {
        SteeringOutput output = SteeringBehaviours::flee(_hook->get_position(), _parent->get_position());
        move(output.direction * _max_speed * dt);
    }
}

SteeringComponent::SteeringComponent(Entity* fish, Entity* hook, float max_speed)
    : _hook(hook), _max_speed(max_speed), Component(fish) {}
    
    bool SteeringComponent::valid_move(const sf::Vector2f& pos) const {
        if (pos.x < 0.0f || pos.x > Parameters::game_width ||
            pos.y < 0.0f || pos.y > Parameters::game_height) {
            return false;
        }
        return true;
    }

    void SteeringComponent::move(const sf::Vector2f& fish) {
        sf::Vector2f new_pos = _parent->get_position() + fish;
        if (valid_move(new_pos)) {
            _parent->set_position(new_pos);
        }
    }

    void SteeringComponent::move(float x, float y) {
        move(sf::Vector2f(x, y));
    }