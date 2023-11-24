#include "Boss.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <typeinfo>
#include "Projectile.h"
#include "Player.h"

#include <iostream>

Boss::Boss(double const x, double const y, std::string const& filename, double const& theta)
: Enemy{x, y, filename, theta}
{}

void Boss::handle_collision(Game_Object* game_object, std::vector<Game_Object*> & object_vector)
{
    
    if(typeid(*game_object) == typeid(Projectile))
    {
        expired = true;
    }
}


void Boss::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    //sf::Vector2f move_enemy;

    //position_vec += move_enemy;
    //sprite.sf::Sprite::setRotation(angle);
    sprite.sf::Sprite::setPosition(position_vec); 

}
