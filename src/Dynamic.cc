#include "Dynamic.h"
#include <SFML/Graphics.hpp>
#include <string>

Dynamic::Dynamic(double const x, double const y, std::string const& filename)
: Game_Object{x, y, filename}
{}