#include "Dynamic.h"
#include <SFML/Graphics.hpp>
#include <string>

Dynamic::Dynamic(float const x, float const y, std::string const& filename, float const& theta)
: Game_Object{x, y, filename, theta}
{}
