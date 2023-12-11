#include "Chainsaw.h"
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "Weapon.h"
#include <string>
#include <vector>
#include <cmath>
#include <iostream>
#include <memory>

Chainsaw::Chainsaw(std::shared_ptr<Game_Object> const& init_player, Data const& game_data, Data_desc const& description)
: Weapon{init_player, game_data, description}
{
    chainsaw_sound.setBuffer(game_data.sounds.at("chainsaw_start_sound"));
    chainsaw_sound.play();
}

void Chainsaw::update(sf::Time const& t_delta,
                     Game_Object_Vector& game_objects)
{
    std::shared_ptr<Game_Object> player = player_ptr.lock();
    // Position
    sf::Vector2f offset {};
    offset.x = player->get_radius()*cos(player->get_angle() * M_PI / 180);
    offset.y = player->get_radius()*sin(player->get_angle() * M_PI / 180); 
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

std::string Chainsaw::get_type_name() 
{
    return "chainsaw";
}

/* Chainsaw is useless with map_collision but it is a requirement
void Chainsaw::map_collision(Map& map, Game_Object_Vector & object_vector)
{   
    if( map.has_collided(get_position().x, get_position().y, get_radius()) )
    {   
        expired = true;
    }
}
*/
