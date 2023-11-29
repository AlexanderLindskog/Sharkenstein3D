#include "Melee.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <typeinfo>
#include "Projectile.h"
#include "Player.h"
#include "Chainpowerup.h"
#include <cmath>
#include "Map.h"
#include <iostream>
#include "Data.h"
#include <memory>

Melee::Melee(float const x, float const y, Data& game_data, Data_desc const& description, 
             float const& theta, std::shared_ptr<Player> const& p_ptr, Map const& map)
: Enemy{x, y, game_data, description, theta, 2, 0, p_ptr, map}
{
}

void Melee::update(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    search(t_delta, object_vector);
} 

void Melee::get_next_movement(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector,
                              sf::Vector2f const distance_vec, float const distance_vec_lenght, int const n)
{
    position_vec += 200 * t_delta.asSeconds() * distance_vec / distance_vec_lenght;
}

bool Melee::n_terms(int const n)
{
    return n == 0;
}

void Melee::use_weapon(std::vector<std::shared_ptr<Game_Object>> & object_vector)
{}

std::string Melee::get_type_name() 
{
    return "melee";
}
