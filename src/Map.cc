#include "Map.h"
#include "Map_Tile.h"
#include <iostream>

Map::Map(std::map<std::string,sf::Texture>& textures) : map_tiles{}
{
    int map_def[5][5] = {   {1,1,1,1,1},
                            {1,1,0,0,1},
                            {1,0,0,0,1},
                            {1,0,0,0,1},
                            {1,1,1,1,1}};

    for (int row = 0; row < 5; row++)
    {
        for (int col = 0; col < 5; col++)
        {   
            //std::cout << row << col << std::endl;
            map_tiles.push_back(new Map_Tile {row, col, map_def[row][col],textures});
            //std::cout << row << col << std::endl;
        }
    }
}

void Map::has_collided(sf::Vector2f);