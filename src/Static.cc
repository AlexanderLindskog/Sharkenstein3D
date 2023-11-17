#include "Static.h"
#include <SFML/Graphics.hpp>
#include <string>

Static::Static(double const x, double const y, std::string const& filename, double const& theta)
: Game_Object{x, y, filename, theta}
{}