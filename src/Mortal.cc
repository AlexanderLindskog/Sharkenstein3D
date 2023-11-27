#include "Mortal.h"
#include <SFML/Graphics.hpp>
#include <string>

Mortal::Mortal(float const x, float const y, std::string const& filename, float const& theta, int init_hp, float invincibility)
: Dynamic{x, y, filename, theta}, hp {init_hp}, invincibility_frame {invincibility}
{}