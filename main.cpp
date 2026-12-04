#include <memory>
#include <ctime>
#include "game_system.hpp"
#include "game_parameters.hpp"
#include "scene.hpp"    

int main() 
{
    //randomise the seed
    std::srand(std::time(nullptr));

    //launch the game
    GameSystem::start(Parameters::game_width, Parameters::game_height, "FIH", std::make_shared<MenuScene>());

    sf::RenderWindow window(sf::VideoMode({ Parameters::game_width, Parameters::game_height }), "FIH");
    window.setVerticalSyncEnabled(true);
    
    return 0;
}
