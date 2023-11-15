#if !defined(MAP_TILE)
#define MAP_TILE

#include <SFML/Graphics.hpp>
#include <vector>


class Map_Tile
{
public:
    Map_Tile(int, int, int);

    int x;
    int y;
    int description;

    sf::RectangleShape sprite;
private:
};

#endif // MAP
