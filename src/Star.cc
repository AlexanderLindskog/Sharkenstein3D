#include "Star.h"
#include "Player.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <iostream>
#include <memory>

Star::Star(float const x, float const y, Data& game_data, float const& theta)
: Static{x, y, game_data, theta}
{   
    set_up_sprite(game_data.textures["star"]);
}

void Star::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    if (typeid(*game_object) == typeid(Player))
    {
        expired = true;
    }
        
}
