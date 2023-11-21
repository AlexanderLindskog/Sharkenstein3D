#include "Mortal.h"
#include <SFML/Graphics.hpp>
#include <string>

Mortal::Mortal(double const x, double const y, std::string const& filename, double const& theta, int init_hp, double invincibility)
: Dynamic{x, y, filename, theta}, hp {init_hp}, invincibility_frame {invincibility}
{}