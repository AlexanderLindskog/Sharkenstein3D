#include "Star.h"
#include "Player.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <iostream>
#include <memory>

Star::Star(float const x, float const y, Data& game_data, Data_desc const& description, float const& theta)
: Static{x, y, game_data, description, theta}
{   
}

void Star::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    if (typeid(*game_object) == typeid(Player))
    {
        expired = true;
    }
        
}

std::string Star::get_type_name() 
{
    return "star";
}


