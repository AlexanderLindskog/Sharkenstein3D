#include "Melee.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <typeinfo>
#include "Projectile.h"
#include "Player.h"
#include "Chainpowerup.h"

#include <iostream>

Melee::Melee(double const x, double const y, std::string const& filename, double const& theta)
: Enemy{x, y, filename, theta, 2, 0}
{}

void Melee::handle_collision(Game_Object* game_object, std::vector<Game_Object*> & object_vector)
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

    if(typeid(*game_object) == typeid(Chainpowerup)) //Damaged by Chainsaw, might slam togheter with getting hit by proctile.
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
    //sf::Vector2f move_enemy;

    //position_vec += move_enemy;
    //sprite.sf::Sprite::setRotation(angle);
    //sprite.sf::Sprite::setPosition(position_vec); 

} 

