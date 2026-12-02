#pragma once
#include <SFML/Graphics.hpp>
#include <string>


//sets global values, help to avoid magic numbers and makes the code more readable
struct Parameters {

	//constant variables
	static constexpr int tile_size = 64;
	static constexpr int grid_cols = 13;
	static constexpr int grid_rows = 8;

	//resolution for the game
	static constexpr int game_width = grid_cols * tile_size;
	static constexpr int game_height = grid_rows * tile_size;

	/*
	Variables for the fish rarity chances

	The rarites go (base odds):

	1% ( == 100): Legendary
	5% ( < 100 AND >= 95): Ultra Rare
	14% ( < 95 AND >= 81): Rare
	35% (< 81 OR >= 46): Uncommon
	45% ( < 46 ): Common
	*/

	//1%
	static constexpr int legendary_chance = 100;

	//5%
	static constexpr int ultra_rare_chance_max = 100;
	static constexpr int ultra_rare_chance_min = 95;

	//14%
	static constexpr int rare_chance_max = 95;
	static constexpr int rare_chance_min = 81;

	//35%
	static constexpr int uncommon_chance_max = 81;
	static constexpr int uncommon_chance_min = 46;

	//45% 
	static constexpr int common_chance = 46;

	static inline const sf::Vector2f hook_size{ 64.f, 64.f };
	static inline const float fish_radius = 32.f;
	static inline const float hook_speed = 400.f;
	static inline const float hook_offset_wall = 10.f;
	static inline const float velocity = 1.0f;


	//main menu sprite sheet, background and button background
	static inline const sf::IntRect menu_bg_rect{ 0,0, 64,64 };

	static inline const sf::IntRect minigame_bg_rect{ 448,0, 64,64 };

	static inline const sf::IntRect minigame_text_box_bg_rect{ 192, 0, 64,64 };

	static inline const sf::IntRect minigame_text_box_rect{ 320, 0, 64,64 };

	//player sprite sheet currently just a singular sprite as the player has no animation yet
	static inline const sf::IntRect player_rect{ 0,0, 64,64 };
	static inline const sf::IntRect player_cast_rect{ 64,0, 64,64 };
	static inline const sf::IntRect minigame_fish{ 64, 0, 64, 64 };
	static inline const sf::IntRect minigame_hook{ 0, 0, 64, 64 };

	//catch progress percentage
	static inline float progress_percentage = 0;

	//the amount of debt they player needs to pay off
	static inline int debt = 50000;

	//Fish and hook overlap
	static inline bool is_overlapping_fish_hook = false;

};