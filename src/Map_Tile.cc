#include "Map_Tile.h"
#include <iostream>

Map_Tile::Map_Tile(int x, int y, char description, std::map<std::string,sf::Texture>& textures)
: x{x}, y{y}, description{description}, sprite{}
{   
    switch (description)
    {
    case 'W':
        sprite.setTexture(textures["brick"]);
        break;
    case 'V':
        break;

    case 'S':
        sprite.setTexture(textures["cobble_with_star"]);
        break;
    default:
        if (isdigit(description))
        {
            sprite.setTexture(textures[std::string(1, description)]);
        }
        else
        {
            sprite.setTexture(textures["cobble"]);
        }
        break;
    }
    sprite.setTextureRect(sf::IntRect(0,0,64,64));
    sprite.setScale(4.f,4.f);
    sprite.setPosition(64 * 4 * x, 64 * 4 * y);
}