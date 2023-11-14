#include <SFML/Graphics.hpp>
#include <string>

#include "Button.h"

using namespace std;

Button::Button(sf::Vector2f size, sf::Vector2f pos, string file_name)
    : texture {}, sprite { size }, pressed { false }
{
    texture.loadFromFile(file_name);
    sprite.setTexture(&texture);
    sprite.setPosition(pos);
    sprite.setOrigin(size.x / 2, size.y / 2);
}

void Button::render(sf::RenderWindow& target) const
{
    target.draw(sprite);
}

bool Button::check_click(sf::Vector2f const& click) const
{
    return sprite.getGlobalBounds().contains(click);
}

void Button::press()
{
    pressed = true;
}

bool Button::is_pressed()
{
    if (pressed)
    {
        pressed = false;
        return true;
    }
    return false;
}