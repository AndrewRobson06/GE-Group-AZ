#pragma once
#include <string>

class FishLogic 
{
public:
	void create_rand();
	int randomise();
	void GetFish();

	std::string get_chosen_fish() const { return _chosen_fish; }
	std::string get_value() const { return _value; }
	int get_rarity() const { return _rarity; }
	
private:
	//int fishID = 0; // Value used to get the fish from the array

	int _fish_ID = 0;

	//int fishRarity = 0; // Get a number between 1 and 100 to determine what rarity the fish is from
	int _fish_rarity = 0;

	//the value of the fish
	std::string _value = 0;

	//the rarity of the fish, used to help the fish AI
	int _rarity = 0;

	//the chosen fish
	std::string _chosen_fish = "";

	bool _hit;

	sf::IntRect _chosen_fish_rect{ 0, 0, 64,64 };

	//all values are placeholders and will be changed

	//List of all legendary fish
	std::string _legendary_fish[2][3] = {
										{ "Blue Crayfish", "Koi",   "Vampire Crab" },
										{ "9600",		   "15000", "12500" }
	};

	int _legendary_fish_array_size = sizeof(_legendary_fish[0]) / sizeof(_legendary_fish[0][0]);

	//List of all ultra rare fish
	std::string _ultra_rare_fish[2][6] = {
										{ "Neon Tetra", "Zebra Pleco", "Lamprey", "Piranha", "Archerfish", "Sturgeon"},
										{ "2350",		"3200",		   "2670",	  "3800",    "2980",       "3150"}
	};

	int _ultra_rare_fish_array_size = sizeof(_ultra_rare_fish[0]) / sizeof(_ultra_rare_fish[0][0]);

	//List of all rare fish
	std::string _rare_fish[2][8] = {
									{ "Steelhead Trout", "Catfish", "Char", "American Eel", "Gar", "White Bass", "Pike", "Arowana"},
									{ "186",			 "170",		"210",	"190",			"215", "122",		 "298",  "240"}
	};

	int _rare_fish_array_size = sizeof(_rare_fish[0]) / sizeof(_rare_fish[0][0]);

	//List of all uncommon fish
	std::string _uncommon_fish[2][6] = {
										{ "Bluegill", "Crab", "Salmon", "Rainbow Trout", "Bass", "Shad"},
										{ "28",		  "26",	  "40",		"30",			 "35",	 "25"}
	};

	int _uncommon_fish_array_size = sizeof(_uncommon_fish[0]) / sizeof(_uncommon_fish[0][0]);

	//List of all common fish
	std::string _common_fish[2][6] = {
										{ "Goldfish", "Perch", "Minnow", "Crayfish", "Brwon Trout", "Carp"},
										{ "10",		  "13",	   "9",		 "15",		 "18",			"12"}
	};

	int _common_fish_array_size = sizeof(_common_fish[0]) / sizeof(_common_fish[0][0]);

};