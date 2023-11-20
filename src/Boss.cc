#include "Boss.h"
#include <SFML/Graphics.hpp>
#include <string>

Boss::Boss(double const x, double const y, std::string const& filename, double const& theta)
: Enemy{x, y, filename, theta}
{}
