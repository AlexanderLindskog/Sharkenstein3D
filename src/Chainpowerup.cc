#include "Chainpowerup.h"
#include <SFML/Graphics.hpp>
#include "Weapon.h"
#include <string>
#include <vector>
#include <cmath>
#include <typeinfo>
#include <iostream>
#include <memory>

Chainpowerup::Chainpowerup(std::shared_ptr<Game_Object> const& init_player, Data& game_data, Data_desc const& description)
: Weapon{init_player, game_data, description, 20}
{
}

void Chainpowerup::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{}

void Chainpowerup::update(sf::Time const& t_delta,
                     std::vector<std::shared_ptr<Game_Object>>& game_objects)
{
    std::shared_ptr<Game_Object> player = player_ptr.lock();
    // Position
    sf::Vector2f offset {};
    offset.x = player->get_radius() * cos(player->get_angle() * M_PI / 180);
    offset.y = player->get_radius() * sin(player->get_angle() * M_PI / 180); 
    position_vec = player->get_position() + offset;

    angle = player->get_angle();

    // Duration
    if (weapon_time - t_delta.asSeconds() >= 0)
    {
        weapon_time -= t_delta.asSeconds();
    }
    else
    {
        expired = true;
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
    expired = true;
}

std::string Chainpowerup::get_type_name() 
{
    return "chainpowerup";
}
