#include "Player_Test.h"
#include <SFML/Graphics.hpp>
#include <string>
//Include sfml/graphics?

Player_Test::Player_Test(double const x, double const y, std::string const& filename)
: Game_Object_test{x, y, filename}, up {false}, down{false}, left{false}, right{false}
{
    /*
    if (!texture.sf::Texture::loadFromFile("shark.png"))
    {
        throw std::logic_error("Could not load texture");
    }   
    sprite.sf::Sprite::setTexture(texture);
    sprite.sf::Sprite::setPosition(sf::Vector2f(x,y));
    auto size { texture.sf::Texture::getSize()};
    sprite.sf::Sprite::setOrigin(size.x / 2, size.y / 2);
    //sprite.sf::Sprite::setScale(2,2);
    */
}

sf::Sprite Player_Test::get_sprite()
{
    return sprite;
}

sf::Texture Player_Test::get_texture()
{
    return texture;
}

sf::Vector2f Player_Test::get_position()
{
    return position_vec;
}

void Player_Test::process_event(sf::Keyboard::Key key, bool checkPressed)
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

void Player_Test::update()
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





