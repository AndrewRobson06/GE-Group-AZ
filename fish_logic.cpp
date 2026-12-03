#include <sstream>
#include <SFML/Graphics.hpp>
#include <string> //add to GDD
#include <cstdlib> //add to GDD
#include <iostream> // add to GDD
#include <ctime> //add to GDD
#include "game_parameters.hpp"
#include "fish_logic.hpp"

using namespace std;

/*
	How the logic for determining what fish will be caught works like this:
	while there is no hit, the algorithm will do cascading rolls to decide the rarity.
	it starts with rolling for legendary and if that fails it rolls again for ultra rare and so on until one hits.
	once a rarity hits, it then chooses a random fish from that rarites array and then returns chosenFish
*/

void FishLogic::create_rand() {

	std::srand(static_cast<unsigned int>(std::time(nullptr)));

}

//get a unique random number each time from 1 to 100
int FishLogic::randomise() {

	//fishRarity = 0;
	_fish_rarity = rand() % 101;

	return _fish_rarity;

}

//determine which fish is to be caught
void FishLogic::GetFish() {

	_hit = false;

	//continue utill a rarity hits
	while (_hit == false) {
		randomise();

		//roll for legendary
		if (_fish_rarity == Parameters::legendary_chance) {

			_rarity = 4; //Legendary

			_fish_ID = rand() % _legendary_fish_array_size; //get a random number used to pick a fish from

			_chosen_fish = _legendary_fish[0][_fish_ID];

			_value = stoi(_legendary_fish[1][_fish_ID]);

			_hit = true;

		}
		else if (_fish_rarity < Parameters::ultra_rare_chance_max &&
					_fish_rarity >= Parameters::ultra_rare_chance_min) {

			_rarity = 3; //Ultra rare

			_fish_ID = rand() % _ultra_rare_fish_array_size; //get a random number used to pick a fish from

			_chosen_fish = _ultra_rare_fish[0][_fish_ID];

			_value = stoi(_ultra_rare_fish[1][_fish_ID]);

			_hit = true;
		}

		else if (_fish_rarity < Parameters::rare_chance_max &&
			_fish_rarity >= Parameters::rare_chance_min) {

			_rarity = 2; //rare

			_fish_ID = rand() % _rare_fish_array_size; //get a random number used to pick a fish from

			_chosen_fish = _rare_fish[0][_fish_ID];

			_value = stoi(_rare_fish[1][_fish_ID]);

			_hit = true;
		}

		else if (_fish_rarity < Parameters::uncommon_chance_max &&
					_fish_rarity >= Parameters::uncommon_chance_min) {

			_rarity = 1; //uncommon

			_fish_ID = rand() % _uncommon_fish_array_size; //get a random number used to pick a fish from

			_chosen_fish = _uncommon_fish[0][_fish_ID];

			_value = stoi(_uncommon_fish[1][_fish_ID]);

			_hit = true;
		}

		//since uncommon failed, it must be common
		else {

			_rarity = 0; //common

			_fish_ID = rand() % _common_fish_array_size; //get a random number used to pick a fish from

			_chosen_fish = _common_fish[0][_fish_ID];

			_value = stoi(_common_fish[1][_fish_ID]);

			_hit = true;

		}
	}
}

	//seed the random number on program start
	/*


	//testing
	string input;
	
	while (true) {

		cout << "enter r to roll, e to exit: ";
		cin >> input;
		cout << "\n";

		if (input == "e") {
			break;
		}

		if (input == "r") {
			getFish();

			//testing values
			std::cout << "Fish ID: " << fishID << "\n";
			std::cout << "Fish rarity: " << fishRarity << "\n";
			std::cout << "chosen fish: " << chosenFish << "\n";
			std::cout << "Value: " << value << "g" << "\n";
			cout << "\n";

			hit = false;

		}
	}
	return 0;
} */