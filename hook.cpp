#include "hook.hpp"
#include "fish.hpp"
#include "game_parameters.hpp"
#include "game_system.hpp"
#include "fish_logic.hpp"
#include "entity.hpp"
#include <iostream>

const sf::Keyboard::Key controls[8] = {
    sf::Keyboard::W,   // Player Up
    sf::Keyboard::S,   // Player Down
    sf::Keyboard::A,   // Player Left
    sf::Keyboard::D,   // Player Right
    sf::Keyboard::Up,  // Player Up
    sf::Keyboard::Down, // Player Down
    sf::Keyboard::Left,  // Player Left
    sf::Keyboard::Right  // Player Right
};

Hook::Hook()
{
	_sprite.setTexture(GameSystem::get_fish_sheet());
	_sprite.setTextureRect(Parameters::minigame_hook);
	_sprite.setOrigin(Parameters::tile_size / 2.f, Parameters::tile_size / 2.f);
}

void Hook::update(float dt)
{
    // handle hook movement
    sf::Vector2f direction(0.0f, 0.0f);

    if ((sf::Keyboard::isKeyPressed(controls[0]) || sf::Keyboard::isKeyPressed(controls[4])) &&
        hook.getPosition().y > hook_size.y / 2.f) {
        direction.y--;
    }
    if ((sf::Keyboard::isKeyPressed(controls[1]) || sf::Keyboard::isKeyPressed(controls[5])) &&
        hook.getPosition().y < game_height - hook_size.y / 2.f) {
        direction.y++;
    }
    if ((sf::Keyboard::isKeyPressed(controls[2]) || sf::Keyboard::isKeyPressed(controls[6])) &&
        hook.getPosition().x > hook_size.x / 2.f) {
        direction.x--;
    }
    if ((sf::Keyboard::isKeyPressed(controls[3]) || sf::Keyboard::isKeyPressed(controls[7])) &&
        hook.getPosition().x < game_width - hook_size.x / 2.f) {
        direction.x++;
    }

    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length > 0.0f) {
        direction /= length;
    }

    hook.move(sf::Vector2f(direction.x * Parameters::hook_speed * dt, direction.y * Parameters::hook_speed * dt));

    // check hook collision
    const float hook_x = hook.getPosition().x;
    const float hook_y = hook.getPosition().y;

    if (hook_y + hook_size.y / 2.f > game_height) {
        // bottom wall
        Entity::move(sf::Vector2f(0.f, -10.f));
    }
    else if (hook_y - hook_size.y / 2.f < 0.f) {
        // top wall
        Entity::move(sf::Vector2f(0.f, 10.f));
    }
    if (hook_x - hook_size.x / 2.f < 0.f) {
        // left wall
        Entity::move(sf::Vector2f(10.f, 0.f));
    }
    else if (hook_x + hook_size.x / 2.f > game_width) {
        // right wall
        Entity::move(sf::Vector2f(-10.f, 0.f));
    }

}