#include "Weapon.h"
#include "Game_Object.h"


Weapon::Weapon(Game_Object* const player, std::string const& filename)
: Dynamic{player->get_position().x, player->get_position().y, filename, player->get_angle()}
{}