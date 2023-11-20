#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <numbers>
#include <vector>
#include <string>

Enemy::Enemy(double const x, double const y, std::string const& filename, double const& theta, int init_hp)
: Mortal{x, y, filename, theta, init_hp}
{}


