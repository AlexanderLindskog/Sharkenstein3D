#if !defined(MAP_TILE)
#define MAP_TILE

#include <SFML/Graphics.hpp>
#include <vector>


class Map_Tile
{
public:
    Map_Tile(int, int, int, std::map<std::string,sf::Texture>&);

    int x;
    int y;
    int description;

    sf::Sprite sprite;
private:
};

#endif // MAP
