#include <SFML/Graphics.hpp>
#include <string>

#include "Button.h"

using namespace std;

Button::Button(sf::Vector2f size, sf::Vector2f pos)
    : texture {}, sprite { size }
{
    texture.loadFromFile("resources/images/Main_Menu.png");
    sprite.setTexture(&texture);
    sprite.setPosition(pos);
}

void Button::render(sf::RenderTarget& target)
{
    target.draw(sprite);
}