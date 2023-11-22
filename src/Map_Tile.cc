#include "Map_Tile.h"
#include <iostream>

Map_Tile::Map_Tile(int x, int y, char description, std::map<std::string,sf::Texture>& textures) : x{x}, y{y}, description{description}, sprite{}
{   
    if (description == '1')
    {
        sprite.setTexture(textures["brick"]);
    }
    else
    {
        sprite.setTexture(textures["cobble"]);
    }
    sprite.setTextureRect(sf::IntRect(0,0,64,64));
    sprite.setScale(4.f,4.f);
    sprite.setPosition(64 * 4 * x, 64 * 4 * y);
    //sprite.setSize(sf::Vector2f(100,100));
    //sprite.setTextureRect(sf::IntRect(0,0,100,100));
}