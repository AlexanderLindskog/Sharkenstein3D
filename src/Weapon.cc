#include <memory>
#include <iostream>
#include <SFML/Graphics.hpp>

#include "Weapon.h"
#include "Game_Object.h"
#include "Data.h"

Weapon::Weapon(std::shared_ptr<Game_Object> const& init_player, Data const& game_data, Data_desc const& description)
: Dynamic{init_player->get_position().x, init_player->get_position().y,
  game_data, description, init_player->get_angle()}, player_ptr{init_player},
  weapon_time{game_data.stats.at(description.data_string).at("weapon_time")}
{
    std::shared_ptr<Game_Object> player = player_ptr.lock();
    if (!player)
    {
        throw std::runtime_error("Player pointer is expired in Weapon constructor");
    }
    sprite.setTexture(game_data.textures.at(data_desc.texture_string));
}

void Weapon::set_expired()
{
    expired = true;
}

void Weapon::render(sf::RenderWindow &, sf::Vector2f, std::vector<float>)
{}

void Weapon::render_hud(sf::RenderWindow& window)
{
    float scale_width {game_data.stats.at(data_desc.data_string).at("sprite_width")};
    float scale_height {game_data.stats.at(data_desc.data_string).at("sprite_height")};

    sf::Vector2u window_size = window.getSize();
    sf::Vector2f texture_size {sprite.getTexture()->getSize()};
    sprite.setScale(window_size.x * scale_width / texture_size.x, window_size.y * scale_height / texture_size.y);

    sf::FloatRect sprite_rect2 = sprite.getGlobalBounds();
    sf::Vector2f sprite_size = sprite.getScale();

    sprite.setOrigin(sprite_size.x/ 2, sprite_size.y / 2);
    sprite.setPosition(window_size.x - sprite_rect2.width, window_size.y - sprite_rect2.height*0.75);
    sprite.setRotation(0);
    window.draw(sprite);
}
