#if !defined(MAP)
#define MAP

#include <vector>

#include "SFML/Graphics.hpp"

class Map
{
public:
    sf::Sprite get_sprite();
private:
    std::vector<std::vector<int>> map;
};

#endif // MAP
