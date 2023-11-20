#include "Map.h"
#include "Map_Tile.h"
#include <iostream>
#include <fstream>
#include <string>

Map::Map(std::map<std::string,sf::Texture>& textures) : map_tiles{}
{
    std::fstream map_file;
                      
    map_file.open("resources/data/map.txt",std::ios::in);
    std::string line;
    int line_nr {};
    
    while(std::getline(map_file,line))
    {
        int row_nr {};
        for (char& c : line)
        {   
            //std::cout << line_nr << row_nr << std::endl;
            map_tiles.push_back(new Map_Tile {row_nr, line_nr, int(c)-48, textures});
            //std::cout << c;
            ++row_nr;
        } 
        //std::cout << '\n';
        ++line_nr;
    }
    //std::cout << std::flush;
    map_file.close();

   
    /*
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
        {
            map.push_back(new Map_Tile {row, col, map_def[row][col]});

        }
    }
    */
}
