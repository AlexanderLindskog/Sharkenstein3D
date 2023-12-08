#include "Enemy.h"
#include <SFML/Graphics.hpp>
#include "Player.h"
#include "Map.h"
#include "Projectile.h"
#include <cmath>
#include <vector>
#include <string>
#include <iostream>
#include "Chainsaw.h"
#include "Data.h"
#include <memory>
#include <limits>
#include <math.h>

Enemy::Enemy(float const x, float const y, Data& game_data, Data_desc const& description, float const& theta,
             std::shared_ptr<Player> const& p_ptr, Map& map)
: Mortal{x, y, game_data, description, theta}, player_ptr{p_ptr}, map{map}, player_last_seen_at{position_vec},
         weapon_cooldown{game_data.stats.at(description.data_string).at("weapon_time")}
{}

void Enemy::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & game_objects)
{
    
    if(typeid(*game_object) == typeid(Projectile) || typeid(*game_object) == typeid(Chainsaw))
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
    if (vec.x > 0)
    {
        angle = 180 * std::atan(vec.y/ vec.x) / M_PI;
    }
    else
    {
        angle = 180 * std::atan(vec.y/ vec.x) / M_PI + 180;
    }
}

void Enemy::search(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    
    std::shared_ptr<Player> player = player_ptr.lock();

    // Vektor som pekar mellan spelaren och Enemy
    sf::Vector2f direction_vec {player->get_position() - position_vec};
    if (len(direction_vec) < std::numeric_limits<float>::epsilon()) //Problem oh Hajen är för nära
    {
        return;
    }
    float enemy_player_len = len(direction_vec);

    //Normering
    direction_vec = direction_vec / len(direction_vec);
    float player_radius =  player -> get_radius();

    
     // Vektor som är ortagonal mot riktnings vektorn, ger slutpunkt för reys från hajen senare.
    float angle = std::atan2(direction_vec.y,direction_vec.x);
    sf::Vector2f plane_vec {static_cast<float>(-std::sin(angle)),static_cast<float>(std::cos(angle))};
    ray_dir = {};
    distance_vec = {};
    distance_wall = {};


    for(int x {-1}; x<=1; x+=1)

    {
        float X = static_cast<float>(x);
        float distance_vec_loop = len(direction_vec*enemy_player_len);

        sf::Vector2f ray_dir_loop = {(direction_vec*enemy_player_len)/distance_vec_loop};

        ray_dir.push_back(ray_dir_loop);
        distance_vec.push_back(distance_vec_loop);

        //Beräkar rutan Hajens rays befinner sig i
        int shark_x { static_cast<int>(std::floor((position_vec.x + radius*plane_vec.x*X) / (64*4)))};
        int shark_y { static_cast<int>(std::floor((position_vec.y + radius*plane_vec.y*X) / (64*4)))};

        int map_x {shark_x};
        int map_y {shark_y};

        float delta_x {std::abs(1/ray_dir_loop.x)};
        float delta_y {std::abs(1/ray_dir_loop.y)};

        int step_x {};
        int step_y {};

        float side_dist_x {};
        float side_dist_y {};

        if (ray_dir_loop.x < 0)
        {
            step_x = -1;
            side_dist_x = ((position_vec.x + radius*plane_vec.x*X)/256 - map_x) * delta_x;
        }
        else
        {
            step_x = 1;
            side_dist_x = (-(position_vec.x + radius*plane_vec.x*X)/256 + map_x + 1.0) * delta_x;

        }
        if (ray_dir_loop.y < 0)
        {
            step_y = -1;
            side_dist_y = ((position_vec.y + radius*plane_vec.y*X)/256 - map_y) * delta_y;
        }
        else
        {
            step_y = 1;
            side_dist_y = (-(position_vec.y + radius*plane_vec.y*X)/256 + map_y + 1.0) * delta_y;
        }

        int side {};

        while(true)
        {
            if(side_dist_x < side_dist_y)
            {
                side_dist_x += delta_x;
                map_x += step_x;
                side = 0;
            }
            else
            {
                side_dist_y += delta_y;
                map_y += step_y;
                side = 1;
            }
            if (map.map_tiles.at(map_x + map.col_nr * map_y)->description != ' ')
            {
                break;
            }   
        }

        if (side == 0)
        {
            distance_wall.push_back((side_dist_x-delta_x)*256);       
        }  
        else
        {
            distance_wall.push_back((side_dist_y-delta_y)*256);
        }
    }

    bool player_seen {distance_wall.at(0) > distance_vec.at(0) && distance_wall.at(2) > distance_vec.at(2)};
    
    if (player_seen) //Spelaren är sedd
    {
        player_last_seen_at = position_vec+direction_vec*enemy_player_len;
        if (enemy_player_len > radius + 0.8f * player->get_radius())
        {
            get_next_movement(t_delta, object_vector, direction_vec*enemy_player_len, distance_vec.at(1), player_seen);
        }
    }
    else  //Spelaren är inte sedd
    {
        sf::Vector2f move_to {player_last_seen_at - position_vec};
        if (len(move_to) > t_delta.asSeconds() * speed) //om spelaren är sedd innan men inte sedd nu?
        {
            get_next_movement(t_delta, object_vector, move_to, len(move_to), player_seen); //Borde gå ett deltasteg
        }
    }
    return;
}

float Enemy::len(sf::Vector2f const vect)
{
    return std::sqrt(vect.x*vect.x + vect.y * vect.y);
}

void Enemy::get_next_movement(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector,
                              sf::Vector2f const distance_vec, float const distance_vec_lenght, bool)
{
    position_vec += speed * t_delta.asSeconds() * distance_vec / distance_vec_lenght;
}