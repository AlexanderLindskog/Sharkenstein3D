#include <memory>
#include <iostream>
#include <SFML/Graphics.hpp>

#include "Weapon.h"
#include "Game_Object.h"
#include "Data.h"

Weapon::Weapon(std::shared_ptr<Game_Object> const& init_player, Data& game_data, Data_desc const& description)
: Dynamic{init_player->get_position().x, init_player->get_position().y,
  game_data, description, init_player->get_angle()}, player_ptr{init_player},
  weapon_time{game_data.stats.at(description.data_string).at("weapon_time")}
{
    /*
    sf::Vector2f sprite_scale = sprite.getScale();
    sprite.setScale(sprite_scale.x*10, sprite_scale.y*10);
    //sprite.setScale(new_width, new_height);
    sf::FloatRect sprite_rect = sprite.getGlobalBounds();
    sprite.setOrigin(sprite_rect.width / 2, sprite_rect.height / 2);
    */
    sf::Vector2f sprite_size1 = sprite.getScale();
    std::cout << sprite_size1.x << " " << sprite_size1.y << std::endl;
    sprite.setTextureRect(sf::IntRect(sf::Vector2i(0,0), sf::Vector2i(sprite.getTexture()->getSize())));
    sprite.setScale(sprite_size1.x*10, sprite_size1.y*10);
    sf::Vector2f sprite_size2 = sprite.getScale();
    std::cout << sprite_size2.x << " " << sprite_size2.y << std::endl;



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

    sf::FloatRect sprite_rect2 = sprite.getGlobalBounds();

    sf::Vector2f sprite_size = sprite.getScale();



    sprite.setOrigin(sprite_size.x/ 2, sprite_size.y / 2);
    sprite.setPosition(window_size.x - sprite_rect2.width, window_size.y - sprite_rect2.height);
    //std::cout << sprite_size.x << " " << sprite_size.y << std::endl;
    //sf::Vector2f sprite_size(
    //    sprite.getTexture()->getSize().x*sprite.getScale().x,
    //    sprite.getTexture()->getSize().y*sprite.getScale().y);
    //sprite.setPosition(1*window_size.x - sprite_size.x / 2, 1*window_size.y- sprite_size.y / 2);
    sprite.setRotation(0);
    window.draw(sprite);
}
