#include <memory>

#include "Weapon.h"
#include "Game_Object.h"


Weapon::Weapon(std::shared_ptr<Game_Object> const& init_player, std::string const& filename, float init_weapon_time)
: Dynamic{init_player->get_position().x, init_player->get_position().y, filename, init_player->get_angle()}, player_ptr{init_player}, weapon_time{init_weapon_time}
{
    std::shared_ptr<Game_Object> player = player_ptr.lock();
    if (!player)
    {
        throw std::runtime_error("Player pointer is expired in Weapon constructor");
    }
}