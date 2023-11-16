#include "Map_Tile.h"
#include <iostream>

Map_Tile::Map_Tile(int x, int y, int description) : x{x}, y{y}, description{description}, sprite{sf::Vector2f(100,100)}
{   
    if (description == 1)
    {
        sprite.setFillColor(sf::Color::Red);
        //std::cout << "Vägg" << std::endl;
    }
    else
    {
        sprite.setFillColor(sf::Color::Green);
        //std::cout << "Inte vägg" << std::endl;
    }
    sprite.setPosition(100 * x, 100 * y);
    //sprite.setSize(sf::Vector2f(100,100));
    //sprite.setTextureRect(sf::IntRect(0,0,100,100));
}