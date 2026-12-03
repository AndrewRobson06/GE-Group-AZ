#include "hook.hpp"
#include "fish.hpp"
#include "game_parameters.hpp"
#include "game_system.hpp"
#include "fish_logic.hpp"
#include "entity.hpp"
#include <iostream>

/*const sf::Keyboard::Key controls[8] = {
    sf::Keyboard::W,   // Player Up
    sf::Keyboard::S,   // Player Down
    sf::Keyboard::A,   // Player Left
    sf::Keyboard::D,   // Player Right
    sf::Keyboard::Up,  // Player Up
    sf::Keyboard::Down, // Player Down
    sf::Keyboard::Left,  // Player Left
    sf::Keyboard::Right  // Player Right
};*/



Hook::Hook()
{
	_sprite.setTexture(GameSystem::get_fish_sheet());
	_sprite.setTextureRect(Parameters::minigame_hook);
	_sprite.setOrigin(Parameters::tile_size / 2.f, Parameters::tile_size / 2.f);

    if (Parameters::input_type == "Arrow Keys") 
    {
        _controls[0] = sf::Keyboard::Up;
        _controls[1] = sf::Keyboard::Down;
        _controls[2] = sf::Keyboard::Left;
        _controls[3] = sf::Keyboard::Right;
    }

    if (Parameters::input_type == "WASD")
    {
        _controls[0] = sf::Keyboard::W;
        _controls[1] = sf::Keyboard::S;
        _controls[2] = sf::Keyboard::A;
        _controls[3] = sf::Keyboard::D;
    }
}

void Hook::update(float dt)
{
        
    // handle hook movement
    sf::Vector2f direction(0.0f, 0.0f);

    if ((sf::Keyboard::isKeyPressed(_controls[0])) &&
        get_position().y > Parameters::hook_size.y / 2.f) {
        direction.y--;
    }
    if ((sf::Keyboard::isKeyPressed(_controls[1])) &&
        get_position().y < Parameters::game_height - Parameters::hook_size.y / 2.f) {
        direction.y++;
    }
    if ((sf::Keyboard::isKeyPressed(_controls[2])) &&
        get_position().x > Parameters::hook_size.x / 2.f) {
        direction.x--;
    }
    if ((sf::Keyboard::isKeyPressed(_controls[3])) &&
        get_position().x < Parameters::game_width - Parameters::hook_size.x / 2.f) {
        direction.x++;
    }

    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length > 0.0f) {
        direction /= length;
    }

    move(sf::Vector2f(direction.x * Parameters::hook_speed * dt, direction.y * Parameters::hook_speed * dt));

    // check hook collision
    const float hook_x = get_position().x;
    const float hook_y = get_position().y;

    if (hook_y + Parameters::hook_size.y / 2.f > Parameters::game_height) {
        // bottom wall
        move(sf::Vector2f(0.f, -10.f));
    }
    else if (hook_y - Parameters::hook_size.y / 2.f < 0.f) {
        // top wall
        move(sf::Vector2f(0.f, 10.f));
    }
    if (hook_x - Parameters::hook_size.x / 2.f < 0.f) {
        // left wall
        move(sf::Vector2f(10.f, 0.f));
    }
    else if (hook_x + Parameters::hook_size.x / 2.f > Parameters::game_width) {
        // right wall
        move(sf::Vector2f(-10.f, 0.f));
    }

}