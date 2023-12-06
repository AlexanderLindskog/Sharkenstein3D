#include "Game_Object.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include "Data.h"
#include <iostream>
#include <memory>

Game_Object::Game_Object(float const x, float const y, Data& game_data, Data_desc const& description, float const& theta)
: sprite{}, position_vec{sf::Vector2f(x,y)}, angle{theta},
  radius{game_data.stats.at(description.data_string).at("radius")},
  expired{false}, game_data{game_data}, data_desc{description}
{
    if ( auto iter = game_data.textures.find(description.texture_string); iter != game_data.textures.end() )
    {
        set_up_sprite(iter->second);
    }
    else
    {
        set_up_sprite(game_data.textures["no_texture"]);
    }
}

void Game_Object::set_up_sprite(sf::Texture& texture, float scale)
{   
        sprite.setTexture(texture);
        sprite.setPosition(position_vec);
        sprite.setScale((radius * 2) / texture.getSize().x * scale, (radius * 2) / texture.getSize().y * scale);
        sprite.setOrigin(texture.getSize().x / 2, texture.getSize().y / 2);
    return;
}

void Game_Object::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & game_objects)
{}

void Game_Object::render(sf::RenderWindow & window, sf::Vector2f based_vect, std::vector<float> len_to_wall)
{
    float perp_len {static_cast<float>(1/std::sqrt(2)*(based_vect.x + based_vect.y))};
    float ort_len {static_cast<float>(1/std::sqrt(2)*(-based_vect.x + based_vect.y))};
    
    sprite.setPosition(sf::Vector2f(640 + ort_len/perp_len * 640 ,360));
    sprite.setScale((1024 * radius * 2) / (perp_len * sprite.getTexture()->getSize().x),
                    (1024 * radius * 2) / (perp_len * sprite.getTexture()->getSize().y));
    sprite.setRotation(0);
    if(perp_len-50 < 256*len_to_wall[std::floor(640 + ort_len/perp_len * 640 )]) 
    {
        window.draw(sprite);
    }
}

sf::Vector2f Game_Object::get_position()
{
    return position_vec;
}

float Game_Object::get_angle()
{
    return angle;
}

float Game_Object::get_radius()
{
    return radius;
}


bool Game_Object::has_collided(Game_Object* const game_object) const
{
    return (std::pow(game_object->get_position().x - position_vec.x, 2) + 
           std::pow(game_object->get_position().y - position_vec.y, 2)) <= std::pow(radius + game_object->get_radius(), 2);
}

bool Game_Object::is_expired() const
{
    return expired;
}

void Game_Object::map_collision(Map& map,std::vector<std::shared_ptr<Game_Object>> & game_objects)
{
    return;
}
