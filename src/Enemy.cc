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

Enemy::Enemy(float const x, float const y, Data& game_data, Data_desc const& description, float const& theta,
             std::shared_ptr<Player> const& p_ptr, Map const& map)
: Mortal{x, y, game_data, description, theta}, player_ptr{p_ptr}, map{map},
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

    // Vektor som pekar mellan spelaren och enemy FRÅN ENEMY!! P-D=E <=> D=P-E
    sf::Vector2f direction_vec {player->get_position() - position_vec};
    float distance_test_shark_to_player {len(direction_vec)};
    if (distance_test_shark_to_player < std::numeric_limits<float>::epsilon())
    {
        return;
    }

    //Beräkar rutan spelaren befinner sig i
    int player_x { static_cast<int>(std::floor(player->get_position().x / (64*4)))};
    int player_y { static_cast<int>(std::floor(player->get_position().y / (64*4)))};
    
    int shark_x { static_cast<int>(std::floor(position_vec.x / (64*4)))};
    int shark_y { static_cast<int>(std::floor(position_vec.y / (64*4)))};

    sf::Vector2f ray_dir {direction_vec};

    int map_x {player_x};
    int map_y {player_y};

    float delta_x {64* 4 * std::sqrt(1 + (ray_dir.y*ray_dir.y)/(ray_dir.x*ray_dir.x))};
    float delta_y {64* 4 * std::sqrt(1 + (ray_dir.x*ray_dir.x)/(ray_dir.y*ray_dir.y))};

    int step_x {};
    int step_y {};

    float side_dist_x {};
    float side_dist_y {};

    if (ray_dir.x < 0)
    {
        step_x = -1;
        side_dist_x = (player_x - map_x) * delta_x;
    }
    else
    {
        step_x = 1;
        side_dist_x = (-player_x + map_x + 1.0) * delta_x;

    }
    if (ray_dir.y < 0)
    {
        step_y = -1;
        side_dist_y = (player_y - map_y) * delta_y;
    }
    else
    {
        step_y = 1;
        side_dist_y = (-player_y + map_y + 1.0) * delta_y;
    }

    float distance_wall {};
    int side {};
    bool continue_search = true;
    while(continue_search)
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
        if (map.map_tiles.at(map_x + map.col_nr * map_y)->description == '1')
        {
            continue_search = false;
        }
         
    }

    if (side == 0)
    {
        distance_wall = (side_dist_x-delta_x);           
    }
    else
    {
        distance_wall = (side_dist_y-delta_y);
    }


    if (distance_wall > distance_test_shark_to_player) //Starta aggro
    {
        //position_vec += speed * t_delta.asSeconds() * direction_vec / distance_test_shark_to_player;
        //Här händer något och hajen ska röra sig mot spalaren, tagit från Tim
        //Dock felskrivet på difference_col/row......
        
        sf::Vector2f copy_vec {position_vec};

        int difference_col {std::abs(player_x - shark_x)}; //ändrat
        int difference_row {std::abs(player_y - shark_y)}; //ändrat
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
            get_next_movement(t_delta, object_vector, direction_vec, distance_test_shark_to_player, n); //Enemys get next movement =0 i h-fil...??
        }
        else
        {
            for(int i {1}; i <= n; ++i)
            {
                get_next_movement(t_delta, object_vector, direction_vec, distance_test_shark_to_player, n);
                copy_vec += direction_vec / (static_cast<float>(n));
                int new_row { static_cast<int>(std::floor(copy_vec.y / (64*4)))};
                int new_col { static_cast<int>(std::floor(copy_vec.x / (64*4)))};
                if(map.map_tiles.at(new_col + map.col_nr * new_row)->description == '1')
                {
                    break;
                }
                if(i == n)
                {
                    get_next_movement(t_delta, object_vector, direction_vec, distance_test_shark_to_player, n);
                }
            }
        }
        
    }
    return;


}

int Enemy::drawstart(float const distance_wall)
{
    float line_height {static_cast<float>((1280 / 2) / distance_wall)};
    float draw_midpoint {static_cast<float>(0.5 * 720)};
    float draw_start {draw_midpoint - line_height / 2};

    return draw_start;
}

int Enemy::drawend(float const distance_wall)
{
    float line_height {static_cast<float>((1280 / 2) / distance_wall)};
    float draw_midpoint {static_cast<float>(0.5 * 720)};
    float draw_end {draw_midpoint + line_height / 2};

    return draw_end;
}

float Enemy::len(sf::Vector2f const vect)
{
    return std::sqrt(vect.x*vect.x + vect.y * vect.y);
}

float Enemy::scalar_prod(sf::Vector2f const vect1, sf::Vector2f const vect2)
{
    return vect1.x*vect2.x + vect1.y*vect2.y; 
}

void Enemy::get_next_movement(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector,
                              sf::Vector2f const distance_vec, float const distance_vec_lenght, int const n)
{
    position_vec += speed * t_delta.asSeconds() * distance_vec / distance_vec_lenght;
}

