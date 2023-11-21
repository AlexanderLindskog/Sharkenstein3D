#include <vector>
#include <string>
#include <cmath>

#include "Rocket_Launcher.h"
#include "Weapon.h"
#include "Projectile.h"

Rocket_Launcher::Rocket_Launcher(Game_Object* const player, std::string const& filename)
: Weapon{player, filename}, cooldown{.5}
{}

void Rocket_Launcher::handle_collision(Game_Object* const)
{}

void Rocket_Launcher::update(sf::Time const& t_delta,
                     std::vector<Game_Object*>& game_objects)
{
    if (cooldown > 0)
    {
        cooldown -= t_delta.asSeconds();
    }
}

void Rocket_Launcher::use(Game_Object* const player, std::vector<Game_Object*>& game_objects)
{
    if (cooldown <= 0)
    {
        sf::Vector2f offset {};
        offset.x = 2 * player->get_radius() * cos(player->get_angle() * M_PI / 180);
        offset.y = 2 * player->get_radius() * sin(player->get_angle() * M_PI / 180);
        offset += player->get_position();

        Game_Object* projectile = new Projectile{offset.x, offset.y, "resources/images/missile.png", player->get_angle()};
        game_objects.push_back(projectile);
        
        cooldown = 0.5;
    }
}