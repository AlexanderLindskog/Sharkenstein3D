#include "Game_Object_test.h"
#include <SFML/Graphics.hpp>
#include <string>

Game_Object_test::Game_Object_test(double const x, double const y, std::string const& filename)
: position_vec{sf::Vector2f(x,y)}
{
    if (!texture.sf::Texture::loadFromFile(filename))
    {
        throw std::logic_error("Could not load texture");
    }   
    sprite.sf::Sprite::setTexture(texture);
    sprite.sf::Sprite::setPosition(position_vec);
    auto size { texture.sf::Texture::getSize()};
    sprite.sf::Sprite::setOrigin(size.x / 2, size.y / 2);
}