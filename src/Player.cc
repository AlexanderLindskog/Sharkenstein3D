#include "Player.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window/Keyboard.hpp>

#include <string>


Player::Player(double const x, double const y, std::string const& filename)
: Mortal{x, y, filename}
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

void Player::update()
{
    sf::Vector2f move_player;
    if( sf::Keyboard::isKeyPressed (sf::Keyboard::Key::W))
    {
        move_player.y -= 0.9f;
    }
       if( sf::Keyboard::isKeyPressed (sf::Keyboard::Key::S))
    {
        move_player.y += 0.9f;
    }
       if( sf::Keyboard::isKeyPressed (sf::Keyboard::Key::D))
    {
        move_player.x += 0.9f;
    }
       if( sf::Keyboard::isKeyPressed (sf::Keyboard::Key::A))
    {
        move_player.x -= 0.9f;
    }
    position_vec += move_player;
    sprite.sf::Sprite::setPosition(position_vec);
}