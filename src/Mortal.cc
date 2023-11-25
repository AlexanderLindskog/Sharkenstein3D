#include "Mortal.h"
#include <SFML/Graphics.hpp>
#include <string>
#include "Data.h"

Mortal::Mortal(double const x, double const y, Data& game_data, double const& theta, int init_hp, double invincibility)
: Dynamic{x, y, game_data, theta}, hp {init_hp}, invincibility_frame {invincibility}
{}