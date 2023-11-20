#include "Range.h"
#include <SFML/Graphics.hpp>
#include <string>

Range::Range(double const x, double const y, std::string const& filename, double const& theta)
: Enemy{x, y, filename, theta}
{}