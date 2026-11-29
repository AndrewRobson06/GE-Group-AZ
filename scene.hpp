#pragma once
#include <vector>
#include <memory>
#include "game_system.hpp"
#include "player.hpp"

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
};

class LakeScene : public Scene 
{
public: 
	void load() override;
	void update(float dt) override;
	void render(sf::RenderWindow& window) override;

private:
	std::vector<sf::Sprite> _bg_tiles;
	std::unique_ptr<Player> _player;
};