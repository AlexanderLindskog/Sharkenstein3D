#include "Projectile_test.h"
#include <SFML/Graphics.hpp>

Projectile_test::Projectile_test(double const x, double const y, std::string const& filename)
: Game_Object_test(x, y, filename)
{}

sf::Sprite Projectile_test::get_sprite()
{
    return sprite;
}

sf::Texture Projectile_test::get_texture()
{
    return texture;
}

sf::Vector2f Projectile_test::get_position()
{
    return position_vec;
}

void Projectile_test::set_position(sf::Vector2f const& position)
{
    position_vec = position;
}

void Projectile_test::update()
{
    position_vec.x += 0.1;
    sprite.sf::Sprite::setPosition(position_vec);
}




