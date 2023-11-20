#include "Melee.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

Melee::Melee(double const x, double const y, std::string const& filename, double const& theta)
: Enemy{x, y, filename, theta}
{}

void Melee::handle_collision(Game_Object* game_object)
{}


void Melee::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    //sf::Vector2f move_enemy;

    //position_vec += move_enemy;
    //sprite.sf::Sprite::setRotation(angle);
    sprite.sf::Sprite::setPosition(position_vec); 

} 

