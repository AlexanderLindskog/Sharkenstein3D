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
    sprite_render_texture.create(1280,720);
}

void Game_Object::set_up_sprite(sf::Texture& texture, float scale)
{   
    //sprite.setTexture(texture);
    //sprite.setPosition(position_vec);
    //sprite.setScale((radius * 2) / texture.getSize().x * scale, (radius * 2) / texture.getSize().y * scale);
    //sprite.setOrigin(texture.getSize().x / 2, texture.getSize().y / 2);
    return;
}

void Game_Object::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & game_objects)
{}

void Game_Object::render(sf::RenderWindow & window, sf::Vector2f based_vect, std::vector<float> len_to_wall)
{   
    sf::VertexArray sprite_lines{sf::Lines};
    
    float straight_len {static_cast<float>(1/std::sqrt(2)*(based_vect.x + based_vect.y))};
    float perpendicular_len {static_cast<float>(1/std::sqrt(2)*(-based_vect.x + based_vect.y))};
    
    float sprite_height {(1280 / 2) * game_data.stats.at(data_desc.data_string).at("sprite_height") / straight_len};
    float half_sprite_width {(1280 / 4) * game_data.stats.at(data_desc.data_string).at("sprite_width") / straight_len};
    float float_point {2 * game_data.stats.at(data_desc.data_string).at("float_point") / straight_len * 256};

    float line_height {static_cast<float>((1280 / 2) / straight_len * 256)};
    float middle_screen_y {static_cast<float>(0.5 * 720)};
    float line_bottom {middle_screen_y + line_height / 2 - float_point};
    
    sf::Vector2u texture_size = game_data.textures.at(data_desc.texture_string).getSize();

    bool can_be_seen {false};

    for (int sprite_col = -half_sprite_width; sprite_col < half_sprite_width; sprite_col++)
    {   
        float middle_sprite_x {640 + perpendicular_len/straight_len * 640};

        if (len_to_wall.at(std::clamp(static_cast<int>(middle_sprite_x + sprite_col), 0, 1279)) > straight_len / 256 && straight_len / 256 < 15)
        {   
            can_be_seen = true;

            sf::Color color {255,255,255};
            color.r *= (1 - straight_len / (15 * 256));
            color.g *= (1 - straight_len / (15 * 256));
            color.b *= (1 - straight_len / (15 * 256));

            float texture_x = (sprite_col + half_sprite_width) / (2 * half_sprite_width) * texture_size.x;
            sprite_lines.append(sf::Vertex(sf::Vector2f(middle_sprite_x + sprite_col, line_bottom - sprite_height), color, sf::Vector2f(texture_x, 0)));
            sprite_lines.append(sf::Vertex(sf::Vector2f(middle_sprite_x + sprite_col, line_bottom), color, sf::Vector2f(texture_x, texture_size.y)));
        }
    }
        
    if (can_be_seen == true)
    {
        sf::RenderStates states;
        states.texture = &game_data.textures.at(data_desc.texture_string);

        sprite_render_texture.clear(sf::Color(0,0,0,0));

        sprite_render_texture.draw(sprite_lines, states);
        sprite_render_texture.display();

        sprite.setTexture(sprite_render_texture.getTexture());
        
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

std::string Game_Object::get_data_string()
{
    return data_desc.data_string;
}

