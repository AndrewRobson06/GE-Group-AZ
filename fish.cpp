#include "fish.hpp"
#include "game_parameters.hpp"
#include "game_system.hpp"
#include "fish_logic.hpp"
#include "entity.hpp"
#include <iostream>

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