#if !defined(MAP)
#define MAP

#include <SFML/Graphics.hpp>
#include <vector>
#include "Map_Tile.h"


class Map
{
public:
    Map(std::map<std::string,sf::Texture>&);

    void move_map();
    void render_map();

    //double x;
    //double y;

    std::vector< Map_Tile* > map_tiles;
};

#endif // MAP
