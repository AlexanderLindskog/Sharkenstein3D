#include "Player.h"
#include "Projectile.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <string>
#include <iostream>
#include <cmath>
#include <vector>


Player::Player(double const x, double const y, std::string const& filename, double const& theta)
: Mortal{x, y, filename, theta}, next_movement{}
{}

void Player::handle_collision(Game_Object* game_object)
{}

void Player::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    /*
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
    */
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
    next_movement = get_next_movement(t_delta);
    position_vec += next_movement;
    sprite.sf::Sprite::setRotation(angle);
    sprite.sf::Sprite::setPosition(position_vec);
}


void Player::map_collision(Map& map)
{   
    if( map.has_collided(get_position(), get_radius() ) == true)
    {   
        std::cout << "Kolliderat" << std::endl;
        position_vec -= next_movement;
        sprite.sf::Sprite::setPosition(position_vec);
    }
    std::cout << get_position().x << ' ' << get_position().y << std::endl;
}

sf::Vector2f Player::get_next_movement(sf::Time const& t_delta)
{   
    next_movement.x = 0.f;
    next_movement.y = 0.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    {
        next_movement.x += 100 * cos(2 * M_PI * angle / 360 - M_PI_2) * t_delta.asSeconds();
        next_movement.y += 100 * sin(2 * M_PI * angle / 360 - M_PI_2) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
    {
        next_movement.x += 100 * cos(2 * M_PI * angle / 360 + M_PI_2) * t_delta.asSeconds();
        next_movement.y += 100 * sin(2 * M_PI * angle / 360 + M_PI_2) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        next_movement.x += 100 * cos(2 * M_PI * angle / 360  + M_PI) * t_delta.asSeconds();
        next_movement.y += 100 * sin(2 * M_PI * angle / 360  + M_PI) * t_delta.asSeconds();
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        next_movement.x += 100 * cos(2 * M_PI * angle / 360) * t_delta.asSeconds();
        next_movement.y += 100 * sin(2 * M_PI * angle / 360) * t_delta.asSeconds();
    }
    return next_movement;
}