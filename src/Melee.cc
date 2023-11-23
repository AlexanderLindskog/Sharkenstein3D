#include "Melee.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <typeinfo>
#include "Projectile.h"
#include "Player.h"
#include <cmath>
#include "Map.h"
#include <iostream>

Melee::Melee(double const x, double const y, std::string const& filename, 
             double const& theta, Player* p_ptr, Map const& map)
: Enemy{x, y, filename, theta, 2, 0, p_ptr, map}
{}

void Melee::handle_collision(Game_Object* game_object)
{
    
    if(typeid(*game_object) == typeid(Projectile))
    {
        if (hp != 1)
        {
            hp -= 1;
        }
        else
        {
            expired = true;
        }
    }
}


void Melee::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    search(t_delta, object_vector);
} 

void Melee::get_next_movement(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector,
                              sf::Vector2f const distance_vec, float const distance_vec_lenght, int const n)
{
    position_vec += 200 * t_delta.asSeconds() * distance_vec / distance_vec_lenght;
}

bool Melee::n_terms(int const n)
{
    return n == 0;
}
