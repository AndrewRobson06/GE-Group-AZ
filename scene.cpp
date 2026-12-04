#include "scene.hpp"
#include "game_parameters.hpp"
#include "player.hpp"
#include "fish.hpp"
#include "fish_logic.hpp"
#include "hook.hpp"
#include <iostream>
#include <cstdlib>
#include <sstream>
#include <iomanip>

//load the main menu

void MenuScene::load()
{
	_bg_tiles.clear();
	sf::Texture& menu_sheet = GameSystem::get_menu_sheet();

	//repeat the water tile sprite over the whole screen
	for (int y = 0; y < Parameters::grid_rows; ++y) 
	{
		for (int x = 0; x < Parameters::game_height; ++x)
		{
			sf::Sprite tile;
			tile.setTexture(menu_sheet);
			tile.setTextureRect(Parameters::menu_bg_rect);
			tile.setPosition(static_cast<float>(x* Parameters::tile_size), static_cast<float>(y* Parameters::tile_size));
			_bg_tiles.push_back(tile);
		}
	}

	//check if font loaded
	if (!_font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf"))
	{
		std::cerr << "Unable to load font. \n";
	}

	_title.setFont(_font);
	_title.setColor(sf::Color::Black);
	_title.setString("FIH");
	_title.setCharacterSize(80);
	_title.setPosition(335, 100);

	_start.setFont(_font);
	_start.setString("Press SPACE to start");
	_start.setCharacterSize(22);
	_start.setPosition(280.f, 270.f);
	_start.setColor(sf::Color::Yellow);

	_restart.setFont(_font);
	_restart.setColor(sf::Color::Black);
	_restart.setString("Press R to restart game");
	_restart.setCharacterSize(25);
	_restart.setPosition(30.f, 450.f);

	_input_text.setFont(_font);
	_input_text.setColor(sf::Color::Black);
	_input_text.setString("Press 1 for Arrow Keys Press 2 for WASD");
	_input_text.setCharacterSize(25);
	_input_text.setPosition(30.f, 340.f);

	_input_type.setFont(_font);
	_input_type.setColor(sf::Color::Black);
	_input_type.setString("Control Type : " + Parameters::input_type);
	_input_type.setCharacterSize(25);
	_input_type.setPosition(30.f, 380.f);

	_exit.setFont(_font);
	_exit.setColor(sf::Color::Black);
	_exit.setString("Press BACKSPACE to quit");
	_exit.setCharacterSize(18);
	_exit.setPosition(10.f, 10.f);

}

//move to the lake scene
void MenuScene::update(float dt)
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
	{
		GameSystem::set_active_scene(std::make_shared<LakeScene>());

	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::R))
	{
		Parameters::debt_amount = 25000;
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num1) && Parameters::input_type == "WASD")
	{
		Parameters::input_type = "Arrow Keys";
		_input_type.setString("Control Type: " + Parameters::input_type);
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Num2) && Parameters::input_type == "Arrow Keys")
	{
		Parameters::input_type = "WASD";
		_input_type.setString("Control Type: " + Parameters::input_type);
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::BackSpace))
	{
		std::exit(1);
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
	window.draw(_restart);
	window.draw(_input_text);
	window.draw(_input_type);
	window.draw(_exit);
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

	//check if font loaded
	if (!_font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf"))
	{
		std::cerr << "Unable to load font. \n";
	}

	_debt.setFont(_font);
	_debt.setString("DEBT:" + std::to_string(Parameters::debt_amount) + "g");
	_debt.setCharacterSize(42);
	_debt.setPosition(50.f, 420.f);

	_how_to_cast.setFont(_font);
	_how_to_cast.setString("Press SPACE to cast. Press again to cancel");
	_how_to_cast.setCharacterSize(20);
	_how_to_cast.setPosition( {Parameters::game_width / 5.f, 300.f});

	_how_to_win.setFont(_font);
	_how_to_win.setString("Keep your hook over the fish to catch it");
	_how_to_win.setCharacterSize(20);
	_how_to_win.setPosition({ Parameters::game_width / 5.f, 340.f });

	_bite_time_text.setFont(_font);
	_bite_time_text.setCharacterSize(20);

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

		std::stringstream sstr;
		sstr << "Bite in " << std::fixed << std::setprecision(1) << Parameters::bite_time;

		_bite_time_text.setString(sstr.str());
		_bite_time_text.setPosition({ Parameters::game_width / 2.5 + 20, Parameters::game_height / 2 - 80 });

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

	if (Parameters::debt_amount <= 0)
	{
		GameSystem::set_active_scene(std::make_shared<VictoryScene>());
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

	window.draw(_debt);
	window.draw(_how_to_cast);
	window.draw(_how_to_win);

	if (Parameters::bite_time < 5)
	{
		window.draw(_bite_time_text);
	}
	
}

void MinigameScene::load()
{
	_bg_tiles.clear();
	_catch_tiles.clear();
	sf::Texture& fish_sheet = GameSystem::get_fish_sheet();
	sf::Sprite chosen_fish;
	chosen_fish.setTexture(fish_sheet);
	bool found_fish = false;


	//repeat the water tile sprite over the whole screen
	for (int y = 0; y < Parameters::grid_rows; ++y)
	{
		for (int x = 0; x < Parameters::game_height; ++x)
		{
			sf::Sprite tile;
			tile.setTexture(fish_sheet);
			tile.setTextureRect(Parameters::minigame_bg_rect);
			tile.setPosition(static_cast<float>(x * Parameters::tile_size), static_cast<float>(y * Parameters::tile_size));
			_bg_tiles.push_back(tile);
		}
	}

	//load the background for a succesful catch
	for (int y = 6; y < Parameters::grid_rows; ++y)
	{
		for (int x = 0; x < Parameters::game_height; ++x)
		{
			sf::Sprite catch_tile;
			catch_tile.setTexture(fish_sheet);
			catch_tile.setTextureRect(Parameters::minigame_text_box_rect);
			catch_tile.setPosition(static_cast<float>(x * Parameters::tile_size), static_cast<float>(y * Parameters::tile_size));
			_catch_tiles.push_back(catch_tile);
		}
	}

	for (int y = 5; y < Parameters::grid_rows; ++y)
	{
		for (int x = 0; x < Parameters::game_height; ++x)
		{
			sf::Sprite catch_tile_bg;
			catch_tile_bg.setTexture(fish_sheet);
			catch_tile_bg.setTextureRect(Parameters::minigame_text_box_bg_rect);
			catch_tile_bg.setPosition(static_cast<float>(x * Parameters::tile_size), static_cast<float>(y * Parameters::tile_size));
			_catch_tiles_bg.push_back(catch_tile_bg);
		}
	}

	//check if font loaded
	if (!_font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf"))
	{
		std::cerr << "Unable to load font. \n";
	}

	_catch_progress.setFont(_font);
	_catch_progress.setString("Catch Progress: "); //catch progress variable);
	_catch_progress.setCharacterSize(22);
	_catch_progress.setPosition(30.f, 30.f);

	_controls.setFont(_font);
	_controls.setColor(sf::Color::Black);
	_controls.setString("Controls: " + Parameters::input_type);
	_controls.setCharacterSize(22);
	_controls.setPosition(220.f, 10.f);

	_return.setFont(_font);
	_return.setString("Press SPACE to return");
	_return.setCharacterSize(18);
	_return.setColor(sf::Color::Black);
	_return.setPosition(550.f, 480.f);

	_fish = std::make_unique<Fish>();

	//randomising where the fish is placed each game
	float random_x_position = static_cast<float>(std::rand() % static_cast<int>(Parameters::game_width));
	float random_y_position = static_cast<float>(std::rand() % static_cast<int>(Parameters::game_height));
	_fish->set_position({ random_x_position, random_y_position });

	_get_fish = std::make_unique<FishLogic>();

	_get_fish->create_rand();

	_get_fish->randomise();

	_get_fish->GetFish();

	_display_fish.setFont(_font);
	_display_fish.setString("You caught a " + _get_fish->get_chosen_fish() + "! Value: " + std::to_string(_get_fish->get_value()) + "g");

	if (_get_fish->get_rarity() == 0) // common
	{
		_display_fish.setColor(sf::Color::Black);
	}
	else if (_get_fish->get_rarity() == 1) //uncommon
	{
		_display_fish.setColor(sf::Color(26, 97, 4)); //darker green
	}
	else if (_get_fish->get_rarity() == 2) //rare
	{
		_display_fish.setColor(sf::Color::Blue);
	}
	else if (_get_fish->get_rarity() == 3) //ultra rare
	{
		_display_fish.setColor(sf::Color::Magenta);
	}
	else if (_get_fish->get_rarity() == 4) //rare
	{
		_display_fish.setColor(sf::Color::Red);
	}

	while (found_fish == false) 
	{
		if (_get_fish->get_chosen_fish() == "Goldfish")
		{
			chosen_fish.setTextureRect(Parameters::goldfish_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Perch")
		{
			chosen_fish.setTextureRect(Parameters::perch_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Minnow")
		{
			chosen_fish.setTextureRect(Parameters::minnow_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Crayfish")
		{
			chosen_fish.setTextureRect(Parameters::crayfish_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Brown Trout")
		{
			chosen_fish.setTextureRect(Parameters::brown_trout_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Carp")
		{
			chosen_fish.setTextureRect(Parameters::carp_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Bluegill")
		{
			chosen_fish.setTextureRect(Parameters::bluegill_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Crab")
		{
			chosen_fish.setTextureRect(Parameters::crab_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Salmon")
		{
			chosen_fish.setTextureRect(Parameters::salmon_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Rainbow Trout")
		{
			chosen_fish.setTextureRect(Parameters::rainbow_trout_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Bass")
		{
			chosen_fish.setTextureRect(Parameters::bass_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Shad")
		{
			chosen_fish.setTextureRect(Parameters::shad_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Steelhead Trout")
		{
			chosen_fish.setTextureRect(Parameters::steelhead_trout_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Catfish")
		{
			chosen_fish.setTextureRect(Parameters::catfish_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Char")
		{
			chosen_fish.setTextureRect(Parameters::char_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "American Eel")
		{
			chosen_fish.setTextureRect(Parameters::american_eel_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Gar")
		{
			chosen_fish.setTextureRect(Parameters::gar_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "White Bass")
		{
			chosen_fish.setTextureRect(Parameters::white_bass_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Pike")
		{
			chosen_fish.setTextureRect(Parameters::pike_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Arowana")
		{
			chosen_fish.setTextureRect(Parameters::arowana_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Neon Tetra")
		{
			chosen_fish.setTextureRect(Parameters::neon_tetra_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Zebra Pleco")
		{
			chosen_fish.setTextureRect(Parameters::zebra_pleco_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Lamprey")
		{
			chosen_fish.setTextureRect(Parameters::lamprey_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Piranha")
		{
			chosen_fish.setTextureRect(Parameters::piranha_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Archerfish")
		{
			chosen_fish.setTextureRect(Parameters::archerfish_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Sturgeon")
		{
			chosen_fish.setTextureRect(Parameters::sturgeon_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Blue Crayfish")
		{
			chosen_fish.setTextureRect(Parameters::blue_crayfish_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Koi")
		{
			chosen_fish.setTextureRect(Parameters::koi_rect);

			found_fish = true;
		}
		else if (_get_fish->get_chosen_fish() == "Vampire Crab")
		{
			chosen_fish.setTextureRect(Parameters::vampire_crab_rect);

			found_fish = true;
		}

		chosen_fish.setPosition(50.f, 420.f);
		_display_chosen_fish.push_back(chosen_fish);
	}


	_display_fish.setCharacterSize(22);
	_display_fish.setPosition(180.f, 420.f);

	_hook = std::make_unique<Hook>();
	_hook->set_position({ Parameters::hook_offset_wall + Parameters::hook_size.x + Parameters::fish_radius * 2.f, Parameters::game_height / 2.f });

	_ai = std::make_unique<SteeringComponent>(_fish.get(), _hook.get(), 60.f);
}

void MinigameScene::update(float dt)
{
	//add code to return if fish caugh and subtract value from debt, else return if failure
	
	if (_fish)
	{
		if (Parameters::progress_percentage < 100)
		{
			_ai->update(dt);
			_fish->update(dt);
			
		}
		
	}

	if (_hook)
	{
		if (Parameters::progress_percentage < 100)
		{
			_hook->update(dt);
		}
		
	}

	const sf::Vector2f hook_position = _hook->get_position();
	const sf::Vector2f fish_position = _fish->get_position();
	const float fish_x = fish_position.x;
	const float fish_y = fish_position.y;
	if (//fish is overlapping hook
		fish_x >= hook_position.x - Parameters::fish_radius &&
		fish_x <= hook_position.x + Parameters::fish_radius &&
		fish_y >= hook_position.y - Parameters::fish_radius &&
		fish_y <= hook_position.y + Parameters::fish_radius)
	{
		//overlapping set to true, progress bar increases
		Parameters::is_overlapping_fish_hook = true;
		if (Parameters::progress_percentage <= 100) {
			//rarity 0 fish is hooked, progress increases by 15% per second
			Parameters::progress_percentage += 1 * (dt * 15);
			//rarity 1 fish is hooked, progress increases by 10% per second
			//Parameters::progress_percentage += 1 * (dt * 10);
			//rarity 2 fish is hooked, progress increases by 8% per second
			//Parameters::progress_percentage += 1 * (dt * 8);
			//rarity 3 fish is hooked, progress increases by 6% per second
			//Parameters::progress_percentage += 1 * (dt * 6);
			//rarity 4 fish is hooked, progress increases by 4% per second
			//Parameters::progress_percentage += 1 * (dt * 4);
			//rarity 5 fish is hooked, progress increases by 2% per second
			//Parameters::progress_percentage += 1 * (dt * 2);
		}
		
	}
	else
	{
		//not overlapping so set to false
		Parameters::is_overlapping_fish_hook = false;
		if (Parameters::progress_percentage < 100)
		{
			Parameters::progress_percentage -= 1 * (dt * 10);
		}
		
	}

	//round to a whole number displaying
	std::stringstream sstr;
	sstr << "Progress: " << std::fixed << std::setprecision(0) << Parameters::progress_percentage << "%";
	
	_catch_progress.setString(sstr.str());
	_catch_progress.setColor(sf::Color::Black);
	_catch_progress.setPosition(10.f, 10.f);

	if (Parameters::progress_percentage >= 100)
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
		{
			Parameters::debt_amount -= _get_fish->get_value();

			Parameters::progress_percentage = 35;

			GameSystem::set_active_scene(std::make_shared<LakeScene>());
		}
	}

	if (Parameters::progress_percentage <= 0)
	{
		GameSystem::set_active_scene(std::make_shared<LakeScene>());

		Parameters::progress_percentage = 35;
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


	if (_hook)
	{
		_hook->render(window);
	}

	window.draw(_catch_progress);

	window.draw(_controls);

	if (Parameters::progress_percentage >= 100)
	{
		for (const auto& catch_tile_bg : _catch_tiles_bg)
		{
			window.draw(catch_tile_bg);
		}

		for (const auto& catch_tile : _catch_tiles)
		{
			window.draw(catch_tile);
		}

		for (const auto& chosen_fish : _display_chosen_fish)
		{
			window.draw(chosen_fish);
		}

		//for (cosnt)
		//window.draw(chosen_fish);

		window.draw(_display_fish);
		window.draw(_return);
		
	}

}

void VictoryScene::load()
{
	_bg_tiles.clear();
	sf::Texture& menu_sheet = GameSystem::get_menu_sheet();

	//repeat the water tile sprite over the whole screen
	for (int y = 0; y < Parameters::grid_rows; ++y)
	{
		for (int x = 0; x < Parameters::game_height; ++x)
		{
			sf::Sprite tile;
			tile.setTexture(menu_sheet);
			tile.setTextureRect(Parameters::menu_bg_rect);
			tile.setPosition(static_cast<float>(x * Parameters::tile_size), static_cast<float>(y * Parameters::tile_size));
			_bg_tiles.push_back(tile);
		}
	}

	//check if font loaded
	if (!_font.loadFromFile("resources/fonts/RobotoMono-Regular.ttf"))
	{
		std::cerr << "Unable to load font. \n";
	}

	_victory_text.setFont(_font);
	_victory_text.setString("YOU PAYED OFF YOUR DEBT!!!");
	_victory_text.setCharacterSize(50);
	_victory_text.setPosition(30.f, 110.f);

	_restart.setFont(_font);
	_restart.setString("Press ENTER to restart");
	_restart.setCharacterSize(20);
	_restart.setPosition(280.f, 270.f);

	_close.setFont(_font);
	_close.setString("Press BACKSPACE to exit");
	_close.setCharacterSize(20);
	_close.setPosition(280.f, 330.f);
}

void VictoryScene::update(float dt)
{
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Enter))
	{
		Parameters::debt_amount = 25000;

		GameSystem::set_active_scene(std::make_shared<MenuScene>());
	}

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::BackSpace))
	{
		std::exit(1);
	}
}

void VictoryScene::render(sf::RenderWindow& window)
{
	for (const auto& tile : _bg_tiles)
	{
		window.draw(tile);
	}

	window.draw(_victory_text);
	window.draw(_restart);
	window.draw(_close);
}