#include "Player.h"
#include <SFML/Graphics.hpp>
#include <string>


Player::Player(double const x, double const y, std::string const& filename)
: Mortal{x, y, filename}, up {false}, down{false}, left{false}, right{false}
{}

sf::Sprite Player::get_sprite()
{
    return sprite;
}

sf::Texture Player::get_texture()
{
    return texture;
}

sf::Vector2f Player::get_position()
{
    return position_vec;
}

void Player::process_event(sf::Keyboard::Key key, bool checkPressed)
{
    if(checkPressed == true)
    {
        if(key == sf::Keyboard::W)
        {
            up = true;
        }
        if(key == sf::Keyboard::S)
        {
            down = true;
        }
        if(key == sf::Keyboard::A)
        {
            right = true;
        }
        if(key == sf::Keyboard::D)
        {
            left = true;
        }
    }
    else 
    {
        up = false;
        down = false;
        left = false;
        right = false;
    }
}

void Player::update()
{
    sf::Vector2f move_player;
    if(up)
    {
        move_player.y -= 5.0f;
        up = false;
    }
       if(down)
    {
        move_player.y += 5.0f;
        down = false;
    }
       if(left)
    {
        move_player.x += 5.0f;
        left = false;
    }
       if(right)
    {
        move_player.x -= 5.0f;
        right = false;
    }
    position_vec += move_player;
    sprite.sf::Sprite::setPosition(position_vec);
}