#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <numbers>
#include <vector>
#include <string>

Enemy::Enemy(double const x, double const y, std::string const& filename, double const& theta)
: Mortal{x, y, filename, theta}
{}



void Enemy::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    sf::Vector2f move_enemy;

    position_vec += move_enemy;
    sprite.sf::Sprite::setRotation(angle);
    sprite.sf::Sprite::setPosition(position_vec); 

} 
