#include "Weapon.h"
#include "Game_Object.h"


Weapon::Weapon(Game_Object* const init_player, std::string const& filename, float init_weapon_time)
: Dynamic{init_player->get_position().x, init_player->get_position().y, filename, init_player->get_angle()}, player{init_player}, weapon_time{init_weapon_time}
{}
void Weapon::set_expired()
{
    expired = true;
}