#include "Static.h"
#include <SFML/Graphics.hpp>
#include <string>
#include "Data.h"
#include <memory>

Static::Static(double const x, double const y, Data& game_data, double const& theta)
: Game_Object{x, y, game_data, theta}
{}

void Static::update(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{}
