#include "Player.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <string>
#include <iostream>
#include <cmath>
#include <numbers>


Player::Player(double const x, double const y, std::string const& filename)
: Mortal{x, y, filename}, rotate{0}  //, up {false}, down{false}, left{false}, right{false}, rotate_clockwise{false}, rotate_counterclockwise{false,}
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

double Player::get_rotation()
{
    return rotate;
}

void Player::update()
{
    sf::Vector2f move_player;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W))
    {
        move_player.x += 0.1 * cos(2* M_PI * rotate / 360 - M_PI_2);
        move_player.y += 0.1 * sin(2 * M_PI * rotate / 360 - M_PI_2);
        //up = false;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S))
    {
        move_player.x += 0.1 * cos(2 * M_PI * rotate / 360 + M_PI_2);
        move_player.y += 0.1 * sin(2 * M_PI * rotate / 360 + M_PI_2);
        //down = false;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A))
    {
        move_player.x += 0.1 * cos(2 * M_PI * rotate / 360  + M_PI);
        move_player.y += 0.1 * sin(2 * M_PI * rotate / 360  + M_PI);
        //left = false;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D))
    {
        move_player.x += 0.1 * cos(2 * M_PI * rotate / 360);
        move_player.y += 0.1 * sin(2 * M_PI * rotate / 360);
        //right = false;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
    {
        rotate -= 0.1;
    }
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
    {
        rotate += 0.1;
    }
    position_vec += move_player;
    sprite.sf::Sprite::setRotation(rotate);
    sprite.sf::Sprite::setPosition(position_vec);
}