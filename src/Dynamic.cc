#include "Dynamic.h"
#include <SFML/Graphics.hpp>
#include <string>

Dynamic::Dynamic(float const x, float const y, Data& game_data, float const& theta)
: Game_Object{x, y, game_data, theta}
{}
