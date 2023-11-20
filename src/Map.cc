#include "Map.h"
#include <iostream>
#include <fstream>
#include <string>

Map::Map() : map{}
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
            map.push_back(new Map_Tile {row_nr, line_nr, int(c)-48});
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
            map.push_back(new Map_Tile {row, col, map_def[row][col]});

        }
    }
    */
}