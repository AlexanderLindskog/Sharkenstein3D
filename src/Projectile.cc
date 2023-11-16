#include "Projectile.h"
#include <SFML/Graphics.hpp>

Projectile::Projectile(double const x, double const y, std::string const& filename)
: Dynamic(x, y, filename)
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

void Projectile::set_position(sf::Vector2f const& position)
{
    position_vec = position;
}

void Projectile::update()
{
    position_vec.x += 0.1;
    sprite.sf::Sprite::setPosition(position_vec);
}
