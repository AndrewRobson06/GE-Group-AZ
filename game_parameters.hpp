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

	//common fish
	static inline const sf::IntRect goldfish_rect{ 0, 64, 64,64 };
	static inline const sf::IntRect perch_rect{ 64, 64, 64,64 };
	static inline const sf::IntRect minnow_rect{ 128, 64, 64,64 };
	static inline const sf::IntRect crayfish_rect{ 320, 64, 64,64 };
	static inline const sf::IntRect brown_trout_rect{ 192, 128, 64,64 };
	static inline const sf::IntRect carp_rect{ 384, 128, 64,64 };

	//uncommon fish
	static inline const sf::IntRect bluegill_rect{ 192, 64, 64,64 };
	static inline const sf::IntRect crab_rect{ 256, 64, 64,64 };
	static inline const sf::IntRect salmon_rect{ 0, 128, 64,64 };
	static inline const sf::IntRect rainbow_trout_rect{ 64, 128, 64,64 };
	static inline const sf::IntRect bass_rect{ 320, 128, 64,64 };
	static inline const sf::IntRect shad_rect{ 0, 192, 64,64 };

	//rare fish
	static inline const sf::IntRect steelhead_trout_rect{ 128, 128, 64,64 };
	static inline const sf::IntRect catfish_rect{ 448, 128, 64,64 };
	static inline const sf::IntRect char_rect{ 64, 192, 64,64 };
	static inline const sf::IntRect american_eel_rect{ 128, 192, 64,64 };
	static inline const sf::IntRect gar_rect{ 192, 192, 64,64 };
	static inline const sf::IntRect white_bass_rect{ 256, 192, 64,64 };
	static inline const sf::IntRect pike_rect{ 64, 256, 64,64 };
	static inline const sf::IntRect arowana_rect{ 320, 256, 64,64 };

	//ultra rare fish
	static inline const sf::IntRect neon_tetra_rect{ 448, 64, 64,64 };
	static inline const sf::IntRect zebra_pleco_rect{ 320, 192, 64,64 };
	static inline const sf::IntRect lamprey_rect{ 384, 192, 64,64 };
	static inline const sf::IntRect piranha_rect{ 0, 256, 64,64 };
	static inline const sf::IntRect archerfish_rect{ 448, 192, 64,64 };
	static inline const sf::IntRect sturgeon_rect{ 256, 256, 64,64 };

	//legendary fish
	static inline const sf::IntRect blue_crayfish_rect{ 384, 64, 64,64 };
	static inline const sf::IntRect koi_rect{ 128, 256, 64,64 };
	static inline const sf::IntRect vampire_crab_rect{ 192, 256, 64,64 };

	//player sprite sheet currently just a singular sprite as the player has no animation yet
	static inline const sf::IntRect player_rect{ 0,0, 64,64 };
	static inline const sf::IntRect player_cast_rect{ 64,0, 64,64 };
	static inline const sf::IntRect minigame_fish{ 64, 0, 64, 64 };
	static inline const sf::IntRect minigame_hook{ 0, 0, 64, 64 };

	//player debt
	static inline int debt_amount = 25000;

	//catch progress percentage
	static inline float progress_percentage = 35;

	//how long it takes to get a bite (go to the minigame)
	static inline float bite_time = 5.0f;

	//Fish and hook overlap
	static inline bool is_overlapping_fish_hook = false;

	//how the hook controls arrow keys or WASD
	static inline std::string input_type = "Arrow Keys";

};