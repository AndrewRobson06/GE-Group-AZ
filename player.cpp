#include "player.hpp"
#include "game_system.hpp"
#include "game_parameters.hpp"

Player::Player()
{
	_sprite.setTexture(GameSystem::get_player_sheet());
	_sprite.setTextureRect(Parameters::player_rect);
	_sprite.setOrigin(Parameters::tile_size / 2.f, Parameters::tile_size / 2.f);
}

void Player::EnterCast(float dt)
{
	if (Player::_in_cast = false && sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
	{
		//temp code
		Player::_bite_time = 5;

		Player::_in_cast = true;

		while (Player::_in_cast = true)
		{
			Player::_bite_time - dt;

			if (Player::_bite_time == 0)
			{
				GameSystem::set_active_scene(std::make_shared<MinigameScene>());

				Player::_in_cast = false;
				Player::_bite_time = 5;
			}

			if (Player::_bite_time > 0 && Player::_in_cast = true && sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
			{
				Player::_in_cast = false;

				Player::_bite_time = 5;
			}
		}
	}
}