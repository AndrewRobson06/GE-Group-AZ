#pragma once
#include <vector>
#include <memory>
#include "game_system.hpp"
#include "player.hpp"
#include "fish.hpp"
#include "hook.hpp"
#include "fish_logic.hpp"

//the main menu which has a repeating water sprite and text for the tile and to prompt the player to press space to start playing

class MenuScene : public Scene 
{
public:
	void load() override;
	void update(float dt) override;
	void render(sf::RenderWindow& window) override;

private:
	std::vector<sf::Sprite> _bg_tiles;
	sf::Font _font;
	sf::Text _title;
	sf::Text _start;
	sf::Text _restart;
	sf::Text _input_text;
	sf::Text _input_type;
	sf::Text _exit;
};

//a repeading lake backgound and the edges are fixed, only the middle part repeats. also contains the player entity

class LakeScene : public Scene 
{
public: 
	void load() override;
	void update(float dt) override;
	void render(sf::RenderWindow& window) override;
	

private:
	std::vector<sf::Sprite> _bg_tiles;
	std::unique_ptr<Player> _player;
	sf::Font _font;
	sf::Text _debt;
	sf::Text _bite_time_text;
	sf::Text _how_to_cast;
	sf::Text _how_to_move;
	sf::Text _how_to_win;
};

class MinigameScene : public Scene
{
public:
	void load() override;
	void update(float dt) override;
	void render(sf::RenderWindow& window) override;

private:
	std::vector<sf::Sprite> _bg_tiles;
	std::vector<sf::Sprite> _catch_tiles;
	std::vector<sf::Sprite> _catch_tiles_bg;
	std::vector<sf::Sprite> _display_chosen_fish;
	sf::Font _font;
	sf::Text _catch_progress;
	sf::Text _display_fish;
	sf::Text _value;
	sf::Text _return;
	sf::Text _controls;
	//code for hook and fish go here
	std::unique_ptr<Fish> _fish;
	std::unique_ptr<Hook> _hook;
	std::unique_ptr<FishLogic> _get_fish;
	std::unique_ptr<SteeringComponent> _ai;

};

class VictoryScene : public Scene
{
public:
	void load() override;
	void update(float dt) override;
	void render(sf::RenderWindow& window) override;
	 
private:
	std::vector<sf::Sprite> _bg_tiles;
	sf::Font _font;
	sf::Text _victory_text;
	sf::Text _close;
	sf::Text _restart;

};