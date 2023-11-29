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
    void render_map(sf::RenderWindow &, sf::Vector2f const, float const, float const);
    bool has_collided(float, float, double);
    int drawend(int const);
    int drawstart(int const);
    float len(sf::Vector2f);
    float scalar_prod(sf::Vector2f, sf::Vector2f);

    std::vector< std::shared_ptr<Map_Tile> > map_tiles;

    int col_nr;
    int row_nr;
    int screen_width = 1280;
    int screen_height = 720;
    int map_width = 50;
    int map_height = 20;

};

#endif // MAP
