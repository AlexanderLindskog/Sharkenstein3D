#include "Projectile.h"
#include <SFML/Graphics.hpp>
#include <cmath>

Projectile::Projectile(double const x, double const y, std::string const& filename)
: Dynamic(x, y, filename), rotate{0}
{}

sf::Sprite Projectile::get_sprite()
{
    return sprite;
}

sf::Texture Projectile::get_texture()
{
    return texture;
}

sf::Vector2f Projectile::get_position()
{
    return position_vec;
}

void Projectile::set_rotation(double const& angle)
{
    rotate = angle;
    sprite.sf::Sprite::setRotation(rotate);
}

void Projectile::set_position(sf::Vector2f const& position)
{
    position_vec = position;
}

void Projectile::update()
{
    position_vec.x += 0.1 * cos(2 * M_PI * rotate / 360);
    position_vec.y += 0.1 * sin(2 * M_PI * rotate / 360);
    sprite.sf::Sprite::setPosition(position_vec);
}