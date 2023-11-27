#include "Star.h"
#include "Player.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <memory>

Star::Star(float const x, float const y, std::string const& filename, float const& theta)
: Static{x, y, filename, theta}
{}

void Star::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    if (typeid(*game_object) == typeid(Player))
    {
        expired = true;
    }
        
}
