#include "Game_Object.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <cmath>
#include "Data.h"
#include <iostream>

Game_Object::Game_Object(double const x, double const y, Data& game_data, double const& theta)
: position_vec{sf::Vector2f(x,y)}, angle{theta}, radius{50}, expired{false}
{   
    /*
    if (!texture.sf::Texture::loadFromFile(filename))
    {
        throw std::logic_error("Could not load texture");
    }
    
    sprite.sf::Sprite::setTexture(texture);
    
    sprite.sf::Sprite::setPosition(position_vec);
    sprite.setScale((radius * 2) / texture.getSize().x, (radius * 2) / texture.getSize().y);
    sprite.sf::Sprite::setOrigin(texture.getSize().x / 2, texture.getSize().y / 2);
    */
}

void Game_Object::set_up_sprite(sf::Texture& texture, sf::Sprite& sprite, float scale)
{
    std::cout << "Här" << std::endl;
    sprite.sf::Sprite::setTexture(texture);
    
    sprite.sf::Sprite::setPosition(position_vec);
    sprite.setScale((radius * 2) / texture.getSize().x * scale, (radius * 2) / texture.getSize().y * scale);
    sprite.sf::Sprite::setOrigin(texture.getSize().x / 2, texture.getSize().y / 2);
}

void Game_Object::handle_collision(Game_Object* game_object, std::vector<Game_Object*> & game_objects)
{}

void Game_Object::render(sf::RenderWindow & window)
{
    sprite.setPosition(position_vec);
    sprite.setRotation(angle);
    window.draw(sprite);
}

sf::Vector2f Game_Object::get_position()
{
    return position_vec;
}

double Game_Object::get_angle()
{
    return angle;
}

double Game_Object::get_radius()
{
    return radius;
}


bool Game_Object::has_collided(Game_Object* const game_object) const
{
    return (std::sqrt(std::pow(game_object->get_position().x - position_vec.x, 2) + 
            std::pow(game_object->get_position().y - position_vec.y, 2)) <= radius + game_object->get_radius());
    
}

bool Game_Object::is_expired() const
{
    return expired;
}

void Game_Object::map_collision(Map& map,std::vector<Game_Object*> & game_objects)
{
    return;
}
