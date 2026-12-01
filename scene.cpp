#include "scene.hpp"
#include "game_parameters.hpp"
#include "player.hpp"
#include "fish.hpp"
#include <iostream>

//load the main menu

void MenuScene::load()
{
	_bg_tiles.clear();
	sf::Texture& menu_sheet = GameSystem::get_menu_sheet();

	//repeat the water tile sprite over the whole screen
	for (int y = 0; y < Parameters::grid_rows; ++y) 
	{
		for (int x = 0; x < Parameters::grid_cols; ++x)
		{
			sf::Sprite tile;
			tile.setTexture(menu_sheet);
			tile.setTextureRect(Parameters::menu_bg_rect);
			tile.setPosition(static_cast<float>(x* Parameters::tile_size), static_cast<float>(y* Parameters::tile_size));
			_bg_tiles.push_back(tile);
		}
	}

	//load the ui
	if (!_font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf"))
	{
		std::cerr << "Unable to load font. \n";
	}

	_title.setFont(_font);
	_title.setString("FIH");
	_title.setCharacterSize(42);
	_title.setPosition(300.f, 90.f);

	_start.setFont(_font);
	_start.setString("Press SPACE to start");
	_start.setCharacterSize(22);
	_start.setPosition(280.f, 170.f);
}

//move to the lake scene
void MenuScene::update(float dt)
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
	{
		GameSystem::set_active_scene(std::make_shared<LakeScene>());

	}
}

//draw background then text so the text appears on top
void MenuScene::render(sf::RenderWindow& window)
{
	for (const auto& tile : _bg_tiles)
	{
		window.draw(tile);
	}

	window.draw(_title);
	window.draw(_start);
}


//load the lake scene

void LakeScene::load()
{
	_bg_tiles.clear();

	sf::Texture& lake_sheet = GameSystem::get_lake_sheet();

	//sheet_col 0 is the left side of the sheet, 1 is the middle and 2 is the right side
	for (int y = 0; y < Parameters::grid_rows; ++y)
	{
		for (int x = 0; x < Parameters::grid_cols; x++)
		{
			int sheet_col = 1;

			if (x == 0)
			{
				sheet_col = 0;
			}
			else if (x == Parameters::grid_cols - 1)
			{
				sheet_col = 2;
			}

			sf::IntRect rect(sheet_col * Parameters::tile_size, y * Parameters::tile_size, Parameters::tile_size, Parameters::tile_size);

			sf::Sprite tile;
			tile.setTexture(lake_sheet);
			tile.setTextureRect(rect);
			tile.setPosition(static_cast<float>(x * Parameters::tile_size), static_cast<float>(y * Parameters::tile_size));
			_bg_tiles.push_back(tile);

		}
	}

	//spawn the player
	_player = std::make_unique<Player>();
	_player->set_position({ Parameters::game_width / 2.f, Parameters::tile_size * 3.8f });
}

//return to the main menu, will adjust so that the player can only retun while they are idle, for example not in a cast
void LakeScene::update(float dt)
{
	if (_player)
	{
		_player->update(dt);

		if (_player->go_to_minigame == true)
		{
			GameSystem::set_active_scene(std::make_shared<MinigameScene>());
			return;
		}

		if (!_player->is_in_cast() && sf::Keyboard::isKeyPressed(sf::Keyboard::Escape))
		{
			GameSystem::set_active_scene(std::make_shared<MenuScene>());
		}
	}
}

//draw the background first then the player
void LakeScene::render(sf::RenderWindow& window)
{
	for (const auto& tile : _bg_tiles)
	{
		window.draw(tile);
	}

	if (_player)
	{
		_player->render(window);
	}
}

void MinigameScene::load()
{
	_bg_tiles.clear();
	sf::Texture& fish_sheet = GameSystem::get_fish_sheet();

	//repeat the water tile sprite over the whole screen
	for (int y = 0; y < Parameters::grid_rows; ++y)
	{
		for (int x = 0; x < Parameters::grid_cols; ++x)
		{
			sf::Sprite tile;
			tile.setTexture(fish_sheet);
			tile.setTextureRect(Parameters::minigame_bg_rect);
			tile.setPosition(static_cast<float>(x * Parameters::tile_size), static_cast<float>(y * Parameters::tile_size));
			_bg_tiles.push_back(tile);
		}
	}

	//load the ui
	if (!_font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf"))
	{
		std::cerr << "Unable to load font. \n";
	}

	_catch_progress.setFont(_font);
	_catch_progress.setString("Catch Progress: "); //catch progress variable);
	_catch_progress.setCharacterSize(22);
	_catch_progress.setPosition(30.f, 30.f);

	_display_fish.setFont(_font);
	_display_fish.setString("You caught a: "); // + _chosen_fish + " Value: " + _value); 
	_display_fish.setCharacterSize(22);
	_display_fish.setPosition(30.f, 200.f);

	_return.setFont(_font);
	_return.setString("Press SPACE to return");
	_return.setCharacterSize(18);
	_return.setPosition(30.f, 230.f);

	_fish = std::make_unique<Fish>();
	_fish->set_position({ Parameters::game_width / 2.f, Parameters::tile_size * 3.8f });
}

void MinigameScene::update(float dt)
{
	//add code to return if fish caugh and subtract value from debt, else return if failure

	if (_fish)
	{
		_fish->update(dt);
	}
}

void MinigameScene::render(sf::RenderWindow& window)
{
	for (const auto& tile : _bg_tiles)
	{
		window.draw(tile);
	}

	if (_fish)
	{
		_fish->render(window);
	}

	window.draw(_catch_progress);
	// add code to draw hook, fish, image of the caught fish and the stone texture as a backgroudn for the text
}