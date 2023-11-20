#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <string>
#include <iostream>
#include <cmath>
#include <numbers>
#include <vector>

#include "Player.h"
#include "Projectile.h"
#include "Rocket_Launcher.h"

Player::Player(double const x, double const y, std::string const& filename, double const& theta)
: Mortal{x, y, filename, theta}, weapon{}
{
    weapon.push(new Rocket_Launcher{this, "resources/images/rocket_launcher.png"});
}

void Player::handle_collision(Game_Object* game_object)
{}

void Player::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{
    // Movement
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
    position_vec += move_player;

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
}