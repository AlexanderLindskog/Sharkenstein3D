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
    bool has_collided(sf::Vector2f);

    std::vector< Map_Tile* > map_tiles;
};

#endif // MAP
