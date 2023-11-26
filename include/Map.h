#if !defined(MAP)
#define MAP

#include <memory>
#include <SFML/Graphics.hpp>
#include <vector>
#include "Map_Tile.h"


class Map
{
public:
    Map(std::map<std::string,sf::Texture>&);

    void move_map();
    void render_map();
    bool has_collided(float, float, double);

    std::vector< std::shared_ptr<Map_Tile> > map_tiles;

    int col_nr;
    int row_nr;
};

#endif // MAP
