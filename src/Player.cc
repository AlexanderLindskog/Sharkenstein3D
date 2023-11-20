#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <string>
#include <iostream>
#include <cmath>
#include <vector>
#include <typeinfo>
<<<<<<< HEAD
#include "Projectile.h"
#include "Melee.h"
=======
>>>>>>> origin/develop

#include "Star.h"
#include "Player.h"
#include "Projectile.h"

Player::Player(double const x, double const y, std::string const& filename, double const& theta)
<<<<<<< HEAD
: Mortal{x, y, filename, theta, 3, 5}
{}

void Player::handle_collision(Game_Object* game_object)
{
    if(typeid(*game_object) == typeid(Melee) && invincibility_frame <= 0)
    {
        if (hp != 1)
        {
            hp -= 1;
            invincibility_frame = 5;
        }
        else
        {
            expired = true;
        }
=======
: Mortal{x, y, filename, theta}, stars_left{5}
{}

void Player::handle_collision(Game_Object* game_object)
{  
    if (typeid(*game_object) == typeid(Star))
    {
        --stars_left;
>>>>>>> origin/develop
    }
}

void Player::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    sf::Vector2f move_player;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    {
        move_player.x += 100 * cos(2 * M_PI * angle / 360 - M_PI_2) * t_delta.asSeconds();
        move_player.y += 100 * sin(2 * M_PI * angle / 360 - M_PI_2) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
    {
        move_player.x += 100 * cos(2 * M_PI * angle / 360 + M_PI_2) * t_delta.asSeconds();
        move_player.y += 100 * sin(2 * M_PI * angle / 360 + M_PI_2) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        move_player.x += 100 * cos(2 * M_PI * angle / 360  + M_PI) * t_delta.asSeconds();
        move_player.y += 100 * sin(2 * M_PI * angle / 360  + M_PI) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        move_player.x += 100 * cos(2 * M_PI * angle / 360) * t_delta.asSeconds();
        move_player.y += 100 * sin(2 * M_PI * angle / 360) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        angle -= 100 * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        angle += 100 * t_delta.asSeconds();
    }
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space))
    {
        Projectile* projectile = new Projectile{position_vec.x, position_vec.y, "resources/images/missile.png", angle};
        object_vector.push_back(projectile);
    }
    position_vec += move_player;
<<<<<<< HEAD
    //sprite.sf::Sprite::setRotation(angle);
    //sprite.sf::Sprite::setPosition(position_vec);
    if (invincibility_frame > 0)
    {
        invincibility_frame -= t_delta.asSeconds();
    }
=======
    sprite.sf::Sprite::setRotation(angle);
    sprite.sf::Sprite::setPosition(position_vec);

    //Creates something when all stars is collected?
    if (stars_left == 0)
    {
        Star* final_star = new Star{640, 320, "resources/images/grand_star.png", 0};
        object_vector.push_back(final_star);
        stars_left = -1;
    }
    
>>>>>>> origin/develop
}