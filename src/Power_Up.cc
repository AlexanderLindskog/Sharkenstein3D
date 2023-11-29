#include "Power_Up.h"
#include "Player.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Data.h"
#include <memory>

Power_Up::Power_Up(float const x, float const y, Data& game_data, Data_desc const& description, float const& theta)
: Static{x, y, game_data, description, theta}
{
}

void Power_Up::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    if (typeid(*game_object) == typeid(Player))
    {
        expired = true;
    }
}

std::string Power_Up::get_type_name() 
{
    return "power_up";
}
