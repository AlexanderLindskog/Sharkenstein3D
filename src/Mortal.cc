#include "Mortal.h"
#include <SFML/Graphics.hpp>
#include <string>

Mortal::Mortal(double const x, double const y, std::string const& filename)
: Dynamic{x, y, filename}
{}