#include "Map.h"
#include "Map_Tile.h"
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>

Map::Map(std::map<std::string,sf::Texture>& textures) : map_tiles{}, col_nr{}, row_nr{0}
{
    std::fstream map_file;
                      
    map_file.open("resources/data/map.txt",std::ios::in);
    std::string line;
    
    while(std::getline(map_file,line))
    {
        col_nr = 0;
        for (char& c : line)
        {   
            //std::cout << line_nr << row_nr << std::endl;
            map_tiles.push_back(new Map_Tile {col_nr, row_nr, int(c)-48, textures});
            //std::cout << c;
            ++col_nr;
        } 
        //std::cout << '\n';
        ++row_nr;
    }
    //std::cout << std::flush;
    map_file.close();
}

bool Map::has_collided(sf::Vector2f position_vector, double radius)
{   
    int player_row { std::floor(position_vector.x / (64*3))};
    int player_col { std::floor(position_vector.y / (64*3))};
    
    std::cout << player_row << ' ' << player_col << std::endl;

    for (int i = -1; i <= 1; i++)
    {
        for (int j = -1; j <= 1; j++)
        {   
            if( i + player_row >=0 && j + player_col >= 0 && j + player_col < row_nr && i + player_row < col_nr)
            {
                int new_row { floor( (position_vector.x + i * radius) / (64 * 3)) };
                int new_col { floor( (position_vector.y + j * radius) / (64 * 3)) };

                if ( new_row == i + player_row && new_col == j + player_col && map_tiles.at(new_row + col_nr * new_col)->description == 1)
                {
                    return true;
                }
                                
            }
        }
    }
    return false;
}

    

