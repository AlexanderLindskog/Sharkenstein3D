#include <memory>
#include <iostream>

#include "Weapon.h"
#include "Game_Object.h"
#include "Data.h"

Weapon::Weapon(std::shared_ptr<Game_Object> const& init_player, Data& game_data, Data_desc const& description)
: Dynamic{init_player->get_position().x, init_player->get_position().y,
  game_data, description, init_player->get_angle()}, player_ptr{init_player},
  weapon_time{game_data.stats.at(description.data_string).at("weapon_time")}
{
    sf::Vector2f sprite_scale = sprite.getScale();
    sprite.setScale(sprite_scale.x*15, sprite_scale.y*15);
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

void Weapon::render(sf::RenderWindow& window)
{}

void Weapon::render_hud(sf::RenderWindow& window)
{
    sf::Vector2u window_size = window.getSize();

    sf::Vector2f sprite_size(
        sprite.getTexture()->getSize().x*sprite.getScale().x,
        sprite.getTexture()->getSize().y*sprite.getScale().y);
    sprite.setPosition(1*window_size.x - sprite_size.x / 2, 1*window_size.y- sprite_size.y / 2);
    //sprite.setPosition(window_size.x, window_size.y);
    sprite.setRotation(0);
    window.draw(sprite);
}