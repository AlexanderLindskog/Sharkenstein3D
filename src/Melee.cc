#include "Melee.h"
#include <SFML/Graphics.hpp>
#include <string>

Melee::Melee(double const x, double const y, std::string const& filename, double const& theta)
: Enemy{x, y, filename, theta}
{}
