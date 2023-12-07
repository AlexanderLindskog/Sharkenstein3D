#include <vector>
#include <string>
#include <cmath>

#include "Minigun.h"
#include "Weapon.h"
#include "Projectile.h"
#include "Data.h"
#include <iostream>

Minigun::Minigun(std::shared_ptr<Game_Object> const& init_player, Data& game_data, Data_desc const& description)
: Weapon{init_player, game_data, description}, ammo{500}, uvRect{}, blink{1}
{
    //Antimation
    sf::Texture& texture {game_data.textures.at(description.texture_string)};
    uvRect.width = texture.getSize().x;
    uvRect.height = texture.getSize().y / 2;
}

void Minigun::update(sf::Time const& t_delta,
                     std::vector<std::shared_ptr<Game_Object>>& game_objects)
{
    std::shared_ptr<Game_Object> player = player_ptr.lock();

    // Update position
    sf::Vector2f offset {};
    offset.x = radius * cos(player->get_angle() * M_PI / 180);
    offset.y = radius * sin(player->get_angle() * M_PI / 180); 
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
        game_objects.push_back(std::make_shared<Projectile>(projectile_offset.x, projectile_offset.y, game_data, Data_desc {"projectile", "bullet"}, angle));
        
        weapon_time = game_data.stats.at(data_desc.data_string).at("weapon_time");
        
        if (--ammo <= 0)
        {
            expired = true;
        }
    }
    //Animation
    Minigun::animate(t_delta);
}

std::string Minigun::get_type_name() 
{
    return "Minigun";
}

void Minigun::animate(sf::Time const& t_delta)
{
    sf::Vector2u current_image {};
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) && blink == 1)
    {
        current_image.y = 1;
        blink = 0;
    }
    else
    {
        current_image.y = 0;
        blink = 1;
    }
    uvRect.left = 0;
    uvRect.top = current_image.y * uvRect.height;
    sprite.setTextureRect(uvRect);
}
