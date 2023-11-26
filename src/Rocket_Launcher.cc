#include <vector>
#include <string>
#include <cmath>

#include "Rocket_Launcher.h"
#include "Weapon.h"
#include "Projectile.h"

Rocket_Launcher::Rocket_Launcher(std::shared_ptr<Game_Object> const& init_player, std::string const& filename)
: Weapon{init_player, filename, 0.5}
{
    sprite.sf::Sprite::setOrigin(texture.getSize().x / 2, texture.getSize().y / 2);
}

void Rocket_Launcher::set_expired()
{
    expired = true;
}

void Rocket_Launcher::update(sf::Time const& t_delta,
                     std::vector<std::shared_ptr<Game_Object>>& game_objects)
{
    std::shared_ptr<Game_Object> player = player_ptr.lock();
    // Update position
    sf::Vector2f offset {};
    offset.x = radius * cos(player->get_angle() * M_PI / 180 + M_PI / 2);
    offset.y = radius * sin(player->get_angle() * M_PI / 180 + M_PI / 2); 
    position_vec = player->get_position() + offset;

    // Angle
    angle = player->get_angle();

    // Fire away!
    if (weapon_time > 0)
    {
        weapon_time -= t_delta.asSeconds();
    }
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
    {
        sf::Vector2f projectile_offset {position_vec};
        projectile_offset.x += 2 * radius * cos(angle * M_PI / 180);
        projectile_offset.y += 2 * radius * sin(angle * M_PI / 180);
        game_objects.push_back(std::make_shared<Projectile>(projectile_offset.x, projectile_offset.y, "resources/images/missile.png", angle));
        
        weapon_time = 0.5;
    }
}
