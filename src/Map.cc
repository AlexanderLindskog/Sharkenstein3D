#include "Map.h"
#include "Map_Tile.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

Map::Map(std::map<std::string,sf::Texture>& textures)
: map_tiles{}, col_nr{}, row_nr{}, texture{}, sprite{}, size{}
{
    std::fstream map_file {};
    std::string line {};
                      
    map_file.open("resources/data/map.txt", std::ios::in);
    
    while(std::getline(map_file,line))
    {
        col_nr = 0;
        for (char& c : line)
        {   
            map_tiles.push_back(std::make_shared<Map_Tile>(col_nr, row_nr, c, textures));
            ++col_nr;
        } 
        ++row_nr;
    }
    map_file.close();
    size.x = map_tiles.back()->x;
    size.y = map_tiles.back()->y;
}

void Map::build_texture()
{
    // Make Map_Tiles a single sprite
    texture.create((size.x + 1) * 256, (size.y + 1) * 256);
    for (auto const& map_tile : map_tiles)
    {
        texture.draw(map_tile->sprite);
    }
    texture.display();
    sprite.setTexture(texture.getTexture());
}

void Map::render_map(sf::RenderWindow& window)
{
    window.draw(sprite);
}

bool Map::has_collided(float x, float y, double radius)
{   
    int player_row { static_cast<int>(std::floor(x / (64*4)))};
    int player_col { static_cast<int>(std::floor(y / (64*4)))};

    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {   
            if( i + player_row >=0 && j + player_col >= 0 && j + player_col < row_nr && i + player_row < col_nr)
            {
                int new_row { static_cast<int>(floor( (x + i * radius) / (64 * 4))) };
                int new_col { static_cast<int>(floor( (y + j * radius) / (64 * 4))) };

                if ( new_row == i + player_row && new_col == j + player_col && map_tiles.at(new_row + col_nr * new_col)->description != ' ')
                {
                    return true;
                }
            }
        }
    }
    return false;
}