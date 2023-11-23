#include "Chainpowerup.h"
#include <SFML/Graphics.hpp>
//#include "Player.h"
//#include "Rocket_Launcher.h"
#include "Weapon.h"
#include <string>
#include <vector>
#include <cmath>
#include <typeinfo>
#include <iostream>

Chainpowerup::Chainpowerup(Game_Object* const player, std::string const& filename)
: Weapon{player, filename, 20}
{

    if(player)
    {
        std::cout << "Chainpowerup constructor called" << std::endl;
        sprite.sf::Sprite::setOrigin(texture.getSize().x / 2 + 10, texture.getSize().y / 2 - 20);
        std::cout << "Chainpowerup constructor successfully executed" << std::endl;
    }
    else
    {
        std::cerr << "Error: Player pointer is nullptr in Chainpowerup constructor" << std::endl;
    }
}

void Chainpowerup::handle_collision(Game_Object* game_object)
{
        
}

void Chainpowerup::update(sf::Time const& t_delta,
                     std::vector<Game_Object*>& game_objects)
{

    // Update position
    sf::Vector2f offset {};
    offset.x = player->get_radius() * cos(player->get_angle() * M_PI / 180);
    offset.y = player->get_radius() * sin(player->get_angle() * M_PI / 180); 
    position_vec = player->get_position() + offset;

    angle = player->get_angle();

    if (weapon_time - t_delta.asSeconds() >= 0)
    {
        weapon_time -= t_delta.asSeconds();
    }
    else
    {
        std::cout << "Chainsaw ska bli expired i update" << std::endl;
        expired = true; //EFTER DENNA JÄVLA PISSSAAAAAAAAAK KOMMER SEGFAULT HATAR MITT LIV OCH KLOCKAN ÄR  03:00!!!
    }
}

void Chainpowerup::render(sf::RenderWindow & window)
{
    sprite.setPosition(position_vec);
    sprite.setRotation(angle);
    window.draw(sprite); 
}

void Chainpowerup::set_expired()
{
    std::cout << "Chainsaw ska bli expired" << std::endl;
    expired = true;
}