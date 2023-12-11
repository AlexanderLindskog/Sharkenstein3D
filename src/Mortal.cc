#include "Mortal.h"
#include <SFML/Graphics.hpp>
#include <string>
#include "Data.h"
#include <memory>

Mortal::Mortal(float const x, float const y, Data const& game_data, Data_desc const& description, float const& theta)
: Dynamic{x, y, game_data, description, theta},
  hp {static_cast<int>(instance_stats.at("hp"))},
  invincibility_frame {0}
{}
