#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include <string>

Enemy::Enemy(double const x, double const y, std::string const& filename, double const& theta)
: Mortal{x, y, filename, theta}
{}

