#include "Star.h"
#include <SFML/Graphics.hpp>
#include <string>
//Include sfml/graphics?

Star::Star(double const x, double const y, std::string const& filename)
: Game_Object_test{x, y, filename}, has_collided{false}
{
    /*
    if (!texture.sf::Texture::loadFromFile("star.png"))
    {
        throw std::logic_error("Could not load texture");
    }   
    sprite.sf::Sprite::setTexture(texture);
    sprite.sf::Sprite::setPosition(x,y);
    auto size { texture.sf::Texture::getSize()};
    sprite.sf::Sprite::setOrigin(size.x / 2, size.y / 2);
    //sprite.sf::Sprite::setScale(2,2);
    */

}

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



/*
Star::~Star()
{
    delete sprite;
    delete texture;
}





*/
/*
void Star::render(sf::RenderWindow & window)
{
    sprite.setPosition(x_pos, y_pos);
    sprite.setTextureRect(sf::IntRect(30, 30, 30, 30));
    window.draw(sprite);
}
*/





