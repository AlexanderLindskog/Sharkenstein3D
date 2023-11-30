#include <memory>

#include "Weapon.h"
#include "Game_Object.h"
#include "Data.h"

Weapon::Weapon(std::shared_ptr<Game_Object> const& init_player, Data& game_data, Data_desc const& description)
: Dynamic{init_player->get_position().x, init_player->get_position().y,
  game_data, description, init_player->get_angle()}, player_ptr{init_player},
  weapon_time{game_data.stats.at(description.data_string).at("weapon_time")}
{
    std::shared_ptr<Game_Object> player = player_ptr.lock();
    if (!player)
    {
        throw std::runtime_error("Player pointer is expired in Weapon constructor");
    }
}

void Weapon::set_expired()
{
    expired = true;
}
