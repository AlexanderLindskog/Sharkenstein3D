#if !defined(MAP)
#define MAP

#include <SFML/Graphics.hpp>
#include <vector>


class Map
{
public:
    Map();
    
    sf::Sprite get_sprite();
private:
    std::vector<std::vector<int>> map_matrix;
};

#endif // MAP
