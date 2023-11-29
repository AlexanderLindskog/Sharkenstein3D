#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Map.h"
#include "Projectile.h"
#include <cmath>
#include <vector>
#include <string>
#include <iostream>
#include "Chainpowerup.h"
#include "Data.h"
#include <memory>
#include <limits>

Enemy::Enemy(float const x, float const y, Data& game_data, Data_desc const& description, float const& theta,
             std::shared_ptr<Player> const& p_ptr, Map const& map)
: Mortal{x, y, game_data, description, theta}, player_ptr{p_ptr}, map{map},
  weapon_cooldown{game_data.stats.at(description.data_string).at("weapon_time")}
{}

void Enemy::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & game_objects)
{
    
    if(typeid(*game_object) == typeid(Projectile) || typeid(*game_object) == typeid(Chainpowerup))
    {
        if (hp != 1)
        {
            hp -= 1;
        }
        else
        {
            expired = true;
        }
    }
}

void Enemy::set_angle(sf::Vector2f const& vec)
{
    if (vec.x < 0)
    {
        angle = 180 * std::atan(vec.y/ vec.x) / M_PI + 90;
    }
    else
    {
        angle = 180 * std::atan(vec.y/ vec.x) / M_PI - 90;
    }
}

void Enemy::search(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    std::shared_ptr<Player> player = player_ptr.lock();
    sf::Vector2f distance_vec {player->get_position() - position_vec};
    float distance_vec_lenght {static_cast<float>(std::sqrt(std::pow(distance_vec.x, 2) + std::pow(distance_vec.y, 2)))};
    if (distance_vec_lenght < std::numeric_limits<float>::epsilon())
    {
        return;
    }
    
    int player_row { static_cast<int>(std::floor(player->get_position().x / (64*4)))};
    int player_col { static_cast<int>(std::floor(player->get_position().y / (64*4)))};

    int shark_row { static_cast<int>(std::floor(position_vec.x / (64*4)))};
    int shark_col { static_cast<int>(std::floor(position_vec.y / (64*4)))};

    sf::Vector2f copy_vec {position_vec};

    int difference_col {std::abs(player_col - shark_col)};
    int difference_row {std::abs(player_row - shark_row)};
    int n;

    if (difference_col < difference_row)
    {
        n = difference_row;
    }
    else
    {
        n = difference_col;
    }
    if (n_terms(n))
    {
        get_next_movement(t_delta, object_vector, distance_vec, distance_vec_lenght, n);
    }
    else
    {
        for(int i {1}; i <= n; ++i)
        {
            copy_vec += distance_vec / (static_cast<float>(n));
            int new_row { static_cast<int>(std::floor(copy_vec.y / (64*4)))};
            int new_col { static_cast<int>(std::floor(copy_vec.x / (64*4)))};
            if(map.map_tiles.at(new_col + map.col_nr * new_row)->description == '1')
            {
                break;
            }
            if(i == n)
            {
                get_next_movement(t_delta, object_vector, distance_vec, distance_vec_lenght, n);
            }
        }
    }
}
