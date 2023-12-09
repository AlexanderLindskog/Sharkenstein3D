#include "Minipowerup.h"
#include <SFML/Graphics.hpp>
#include <string>
#include "Data.h"

Minipowerup::Minipowerup(float const x, float const y, Data const& game_data, Data_desc const& description, float const& theta)
: Power_Up{x, y, game_data, description, theta}
{}

std::string Minipowerup::get_type_name() 
{
    return "minipowerup";
}
