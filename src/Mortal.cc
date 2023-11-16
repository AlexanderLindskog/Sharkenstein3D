#include "Mortal.h"
#include <SFML/Graphics.hpp>
#include <string>

Mortal::Mortal(double const x, double const y, std::string const& filename, double const& theta)
: Dynamic{x, y, filename, theta}
{}