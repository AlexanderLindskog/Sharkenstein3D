#include "Melee.h"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <numbers>
#include <vector>
#include <string>

Melee::Melee(double const x, double const y, std::string const& filename, double const& theta)
: Enemy{x, y, filename, theta}
{}

void Melee::handle_collision(Game_Object* game_object)
{}


