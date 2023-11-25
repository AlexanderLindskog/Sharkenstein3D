#include "Dynamic.h"
#include <SFML/Graphics.hpp>
#include <string>

Dynamic::Dynamic(double const x, double const y, Data& game_data, double const& theta)
: Game_Object{x, y, game_data, theta}
{}

Dynamic::~Dynamic()
{}
