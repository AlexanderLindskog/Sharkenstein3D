#include "Static.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <memory>

Static::Static(double const x, double const y, std::string const& filename, double const& theta)
: Game_Object{x, y, filename, theta}
{}

void Static::update(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{}
