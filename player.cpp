#include "player.hpp"
#include "game_system.hpp"
#include "game_parameters.hpp"
#include <iostream>
Player::Player()
{
	_sprite.setTexture(GameSystem::get_player_sheet());
	_sprite.setTextureRect(Parameters::player_rect);
	_sprite.setOrigin(Parameters::tile_size / 2.f, Parameters::tile_size / 2.f);
}

void Player::update(float dt)
{
	Entity::update(dt);
	EnterCast(dt);

	if (Player::_in_cast == true)
	{
		_sprite.setTextureRect(Parameters::player_cast_rect);
	}
	else
	{
		_sprite.setTextureRect(Parameters::player_rect);
	}
}

void Player::EnterCast(float dt)
{
	
	//stops player from imediatly going into a cast from the main menu 
	bool space_pressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Space);
	bool space_just_pressed = space_pressed && !_space_was_pressed;
	_space_was_pressed = space_pressed;
	if (_in_cast == false)
	{
		if (space_just_pressed)
		{
			_in_cast = true;
			Parameters::bite_time = 5.0f; // about 5 seconds
		}

	}
	else
	{
		Parameters::bite_time -= dt;

		if (Parameters::bite_time <= 0.0f)
		{
			go_to_minigame = true;
			_in_cast = false;
			Parameters::bite_time = 5.0f;
		}

		else if (space_just_pressed) 
		{
			//cancel the cast
			_in_cast = false;
			Parameters::bite_time = 5.0f;
		}
	}
}