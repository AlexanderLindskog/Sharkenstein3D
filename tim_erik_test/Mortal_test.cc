#include "Mortal_test.h"
#include <SFML/Graphics.hpp>
#include <string>

Mortal_test::Mortal_test(double const x, double const y, std::string const& filename)
: Dynamic_test{x, y, filename}
{}