#include <iostream>
#include "game_system.hpp"

std::shared_ptr<Scene> GameSystem::_active_scene = nullptr;
sf::Texture GameSystem::_menu_sheet;
sf::Texture GameSystem::_lake_sheet;
sf::Texture GameSystem::_player_sheet;
sf::Texture GameSystem::_fish_sheet;

sf::Texture& GameSystem::get_menu_sheet() { return _menu_sheet; }
sf::Texture& GameSystem::get_lake_sheet() { return _lake_sheet; }
sf::Texture& GameSystem::get_player_sheet() { return _player_sheet; }
sf::Texture& GameSystem::get_fish_sheet() { return _fish_sheet; }

void GameSystem::set_active_scene(std::shared_ptr<Scene> scene) 
{
	//remove the previous scene is one is already running
	if (_active_scene) 
	{
		_active_scene->unload();
	}
	_active_scene = scene;

	//swap to the new scene and load its assets
	if (_active_scene) 
	{
		_active_scene->load();
	}
}

void GameSystem::start(unsigned int width, unsigned int height, const std::string& title, std::shared_ptr<Scene> inital_scene)
{
	sf::RenderWindow window(sf::VideoMode(width, height), title);
	window.setVerticalSyncEnabled(true);

	//load assets
	if (!_menu_sheet.loadFromFile("resources/img/mainMenu_sheet.png"))
	{
		std::cerr << "Unable to load mainMenu_sheet.png.\n";
	}

	if (!_lake_sheet.loadFromFile("resources/img/lake_sheet.png"))
	{
		std::cerr << "Unable to load lake_sheet.png.\n";
	}

	if (!_player_sheet.loadFromFile("resources/img/player_sheet.png"))
	{
		std::cerr << "Unable to load player_sheet.png.\n";
	}

	if (!_fish_sheet.loadFromFile("resources/img/fish_sheet.png"))
	{
		std::cerr << "Unable to load fish_sheet.png.\n";
	}

	//open the main menu
	set_active_scene(inital_scene);

	sf::Clock clock;
	while (window.isOpen()) 
	{
		float dt = clock.restart().asSeconds();

		//close the window
		sf::Event event;
		while (window.pollEvent(event)) 
		{
			if (event.type == sf::Event::Closed) 
			{
				window.close();
			}
		}

		window.clear();
		if (_active_scene) 
		{
			_active_scene->update(dt);
			_active_scene->render(window);
		}
		window.display();
	}

	//unload the scene then close the program
	if (_active_scene) 
	{
		_active_scene->unload();
	}
}