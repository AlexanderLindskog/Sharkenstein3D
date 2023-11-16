#include "Map.h"
#include <iostream>

Map::Map() : map{}
{
    int map_def[][5] = {    {1,1,1,1,1},
                            {1,1,0,0,1},
                            {1,0,0,0,1},
                            {1,0,0,0,1},
                            {1,1,1,1,1}};

    for (int row = 0; row < 5; row++)
    {
        for (int col = 0; col < 5; col++)
        {
            map.push_back(new Map_Tile {row, col, map_def[row][col]});
            //std::cout << row << col << std::endl;
        }
    }
}