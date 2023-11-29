#include "Chainsaw.h"

Chainsaw::Chainsaw(Game_Object* const player, Data& game_data, Data_desc const& description)
: Weapon{player, game_data, description}, duration{20}
{}

void Chainsaw::handle_collision(Game_Object* const)
{}

void Chainsaw::update(sf::Time const& t_delta,
                     std::vector<Game_Object*>& game_objects)
{
    if (duration > 0)
    {
        duration -= t_delta.asSeconds();
    }
    else
    {
        expired = true;
    }
}

void Chainsaw::use(Game_Object* const player, std::vector<Game_Object*>& game_objects)
{
    if (duration <= 0)
    {
        Game_Object* projectile = new Projectile{offset.x, offset.y, "resources/images/missile.png", player->get_angle()};
        game_objects.push_back(projectile);
    }
}

std::string Chainsaw::get_type_name() 
{
    return "chainsaw";
}
