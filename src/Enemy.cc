#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <numbers>
#include <vector>
#include <string>

Enemy::Enemy(double const x, double const y, std::string const& filename, double const& theta, int init_hp, double invincibility)
: Mortal{x, y, filename, theta, init_hp, invincibility}
{}


