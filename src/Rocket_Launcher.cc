#include <vector>
#include <string>
#include <cmath>

#include "Rocket_Launcher.h"
#include "Weapon.h"
#include "Projectile.h"
#include "Data.h"
#include <iostream>

Rocket_Launcher::Rocket_Launcher(Game_Object* const player, Data& game_data)
: Weapon{player, game_data, 0.5}
{
    set_up_sprite(game_data.textures["rocket_launcher"], sprite);
    //sprite.sf::Sprite::setOrigin(texture.getSize().x / 2, texture.getSize().y / 2);
}

void Rocket_Launcher::set_expired()
{
    expired = true;
}

void Rocket_Launcher::update(sf::Time const& t_delta,
                     std::vector<Game_Object*>& game_objects)
{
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
        Game_Object* projectile = new Projectile{projectile_offset.x, projectile_offset.y, game_data, angle};

        std::cout << position_vec.x << ' ' << position_vec.y << ' '
        << projectile_offset.x << ' ' << projectile_offset.y << std::endl;
        
        game_objects.push_back(projectile);
        
        weapon_time = 0.5;
    }
}
