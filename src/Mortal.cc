#include "Mortal.h"
#include <SFML/Graphics.hpp>
#include <string>
#include "Data.h"
#include <memory>

Mortal::Mortal(float const x, float const y, Data& game_data, Data_desc const& description, float const& theta)
: Dynamic{x, y, game_data, description, theta},
  hp {static_cast<int>(game_data.stats.at(description.data_string).at("hp"))},
  invincibility_frame {game_data.stats.at(description.data_string).at("invincibility")}
{}
