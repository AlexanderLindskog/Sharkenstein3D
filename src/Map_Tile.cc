#include "Map_Tile.h"
#include <iostream>

Map_Tile::Map_Tile(int x, int y, int description) : x{x}, y{y}, description{description}, sprite{sf::Vector2f(100,100)}
{   
    if (description == 1)
    {
        sprite.setFillColor(sf::Color::Red);
    }
    else if (description == 2)
    {
        sprite.setFillColor(sf::Color::White);
    }
    else
    {
        sprite.setFillColor(sf::Color::Green);
    }
    sprite.setPosition(100 * x, 100 * y);

}