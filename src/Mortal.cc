#include "Mortal.h"
#include <SFML/Graphics.hpp>
#include <string>
#include "Data.h"

Mortal::Mortal(float const x, float const y, Data& game_data, Data_desc const& description, float const& theta, int init_hp, float invincibility)
: Dynamic{x, y, game_data, description, theta}, hp {init_hp}, invincibility_frame {invincibility}
{}
