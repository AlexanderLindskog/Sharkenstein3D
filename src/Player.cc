#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <string>
#include <iostream>
#include <cmath>
#include <vector>
#include <typeinfo>
#include "Projectile.h"
#include "Melee.h"
#include "Star.h"
#include "Player.h"

#include "Boss.h"
#include "Projectile.h"
#include "Rocket_Launcher.h"

Player::Player(double const x, double const y, std::string const& filename, double const& theta)
: Mortal{x, y, filename, theta, 3, 1}, stars_left{6}, weapon{}, next_movement{}, won_game{false}
{
    weapon.push(new Rocket_Launcher{this, "resources/images/rocket_launcher.png"});
}

void Player::handle_collision(Game_Object* game_object)
{
    if((typeid(*game_object) == typeid(Melee) || typeid(*game_object) == typeid(Boss) || typeid(*game_object) == typeid(Projectile)) && invincibility_frame <= 0)
    {
        hp -= 1;
        invincibility_frame = 1;
    } 
    if (typeid(*game_object) == typeid(Star))
    {
        if (stars_left > 0)
        {
            --stars_left;
        }
        else
        {
            won_game = true;
        }
    }
}

void Player::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    // Rotation
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        angle -= 300 * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        angle += 300 * t_delta.asSeconds();
    }

    // Movement
    position_vec += get_next_movement(t_delta);
    sprite.sf::Sprite::setRotation(angle);
    sprite.sf::Sprite::setPosition(position_vec);

    // Weapon
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
    {
        weapon.top()->use(this, object_vector);
    }
    weapon.top()->update(t_delta, object_vector);
    if (weapon.top()->is_expired())
    {
        delete weapon.top();
        weapon.pop();
    }

    // Invincibillity
    if (invincibility_frame > 0)
    {
        invincibility_frame -= t_delta.asSeconds();
    }
    
    // Creates something when all stars is collected?
    if (stars_left == 0)
    {
        Star* final_star = new Star{6656, 1536, "resources/images/grand_star.png", 0};
        object_vector.push_back(final_star);
        stars_left = -1;
    } 
}

void Player::set_position(double const x, double const y)
{
    position_vec.x = x;
    position_vec.y = y;
}

void Player::map_collision(Map& map,std::vector<Game_Object*> & game_objects)
{   
    if( map.has_collided(get_position(), get_radius() ) == true)
    {   
        position_vec -= next_movement;
        sprite.sf::Sprite::setPosition(position_vec);
    }
}

sf::Vector2f Player::get_next_movement(sf::Time const& t_delta)
{   
    int speed{300};
    next_movement.x = 0.f;
    next_movement.y = 0.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))//W
    {
        next_movement.x += speed * cos(2 * M_PI * angle / 360 - M_PI_2) * t_delta.asSeconds();
        next_movement.y += speed * sin(2 * M_PI * angle / 360 - M_PI_2) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))//D
    {
        next_movement.x += speed * cos(2 * M_PI * angle / 360 + M_PI_2) * t_delta.asSeconds();
        next_movement.y += speed * sin(2 * M_PI * angle / 360 + M_PI_2) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))//A
    {
        next_movement.x += speed * cos(2 * M_PI * angle / 360  + M_PI) * t_delta.asSeconds();
        next_movement.y += speed * sin(2 * M_PI * angle / 360  + M_PI) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))//D
    {
        next_movement.x += speed * cos(2 * M_PI * angle / 360) * t_delta.asSeconds();
        next_movement.y += speed * sin(2 * M_PI * angle / 360) * t_delta.asSeconds();
    }
    return next_movement;
}

bool Player::has_won() const
{
    return won_game;
}

bool Player::is_dead() const
{
    return hp <= 0;
}
