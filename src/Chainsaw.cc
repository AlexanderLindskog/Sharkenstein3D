#include "Chainsaw.h"
#include <SFML/Graphics.hpp>
#include "Weapon.h"
#include <string>
#include <vector>
#include <cmath>
#include <typeinfo>
#include <iostream>
#include <memory>

Chainsaw::Chainsaw(std::shared_ptr<Game_Object> const& init_player, Data& game_data, Data_desc const& description)
: Weapon{init_player, game_data, description}
{
}

void Chainsaw::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{}

void Chainsaw::update(sf::Time const& t_delta,
                     std::vector<std::shared_ptr<Game_Object>>& game_objects)
{
    std::shared_ptr<Game_Object> player = player_ptr.lock();
    // Position
    sf::Vector2f offset {};
    offset.x = player->get_radius()*cos(player->get_angle() * M_PI / 180);
    offset.y = player->get_radius()*sin(player->get_angle() * M_PI / 180); 
    position_vec = player->get_position() + offset;

    angle = player->get_angle();
    sprite.setScale(0.5f, 0.8f);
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

void Chainsaw::render(sf::RenderWindow & window, sf::Vector2f const player_pos,std::vector<float> lista)
{
    sprite.setPosition(position_vec);
    sprite.setRotation(angle);
    window.draw(sprite); 
}

std::string Chainsaw::get_type_name() 
{
    return "chainsaw";
}
