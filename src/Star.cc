#include "Star.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

Star::Star(double const x, double const y, std::string const& filename, double const& theta)
: Static{x, y, filename, theta}
{}

void Star::update(sf::Time const& t_delta, std::vector<Game_Object*> & object_vector)
{}

void Star::handle_collision(Game_Object* & game_object)
{
    position_vec += sf::Vector2f(640, 640);
}





