#include "Power_Up.h"
#include "Player.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Data.h"
#include <memory>

Power_Up::Power_Up(double const x, double const y, Data& game_data, double const& theta)
: Static{x, y, game_data, theta}
{}

void Power_Up::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    if (typeid(*game_object) == typeid(Player))
    {
        expired = true;
    }
}