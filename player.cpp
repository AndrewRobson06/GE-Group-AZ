#include "player.hpp"
#include "game_system.hpp"
#include "game_parameters.hpp"

Player::Player()
{
	_sprite.setTexture(GameSystem::get_player_sheet());
	_sprite.setTextureRect(Parameters::player_rect);
	_sprite.setOrigin(Parameters::tile_size / 2.f, Parameters::tile_size / 2.f);
}