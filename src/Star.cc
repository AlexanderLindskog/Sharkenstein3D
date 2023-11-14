#include "Star.h"
#include <SFML/Graphics.hpp>
#include <string>

Star::Star(double const x, double const y, std::string const& filename)
: Static{x, y, filename}, has_collided{false}
{}

sf::Sprite Star::get_sprite()
{
    return sprite;
}

sf::Texture Star::get_texture()
{
    return texture;
}

void Star::update()
{
    if(has_collided)
    {
        collision();
    }
    sprite.sf::Sprite::setPosition(position_vec);
}

void Star::collides()
{
    has_collided = true;
}

void Star::collision()
{
    position_vec += sf::Vector2f(640, 640);
}





