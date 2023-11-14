#include "Static.h"
#include <SFML/Graphics.hpp>
#include <string>

Static::Static(double const x, double const y, std::string const& filename)
: Game_Object{x, y, filename}
{}