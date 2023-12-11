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
: Weapon{init_player, game_data, description}, uvRect{}, blink{1}
{
    //Antimation
    sf::Texture& texture {game_data.textures.at(description.texture_string)};
    uvRect.width = texture.getSize().x;
    uvRect.height = texture.getSize().y / 2;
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

    // Duration
    if (weapon_time - t_delta.asSeconds() >= 0)
    {
        weapon_time -= t_delta.asSeconds();
    }
    else
    {
        expired = true;
    }
    //Animation
    Chainsaw::animate(t_delta);
}

std::string Chainsaw::get_type_name() 
{
    return "chainsaw";
}

void Chainsaw::animate(sf::Time const& t_delta)
{
    sf::Vector2u current_image {};
    if (blink == 1)
    {
        current_image.y = 1;
        blink = 0;
    }
    else
    {
        current_image.y = 0;
        blink = 1;
    }
    uvRect.left = 0;
    uvRect.top = current_image.y * uvRect.height;
    sprite.setTextureRect(uvRect);
}

