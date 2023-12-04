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

    // Vektor som pekar mellan spelaren och enemy FRÅN ENEMY!! P-D=E <=> D=P-E, längd > 1......
    sf::Vector2f direction_vec {player->get_position() - position_vec};
    if (len(direction_vec) < std::numeric_limits<float>::epsilon()) //Problem oh Hajen är för nära
    {
        return;
    }
    old_legnt_direction_vec = len(direction_vec);
    //Nu längd ett
    direction_vec = direction_vec / len(direction_vec);

    float player_radius =  player -> get_radius();

    //Beräkar rutan spelaren befinner sig i
    int player_x { static_cast<int>(std::floor(player->get_position().x / (64*4)))};
    int player_y { static_cast<int>(std::floor(player->get_position().y / (64*4)))};
    
    int shark_x { static_cast<int>(std::floor(position_vec.x / (64*4)))};
    int shark_y { static_cast<int>(std::floor(position_vec.y / (64*4)))};

     // Vektor som är ortagonal mot riktnings vektorn, ger slutpunkt för reys från hajen senare.
    float angle = std::atan2(direction_vec.y,direction_vec.x);
    sf::Vector2f plane_vec {static_cast<float>(-std::sin(angle)),
                            static_cast<float>(std::cos(angle))};

    for(int x {-1}; x<=1; x+=1)

    {
        float X = static_cast<float>(x);

        float legnth_dir_vec_loop = len(direction_vec*old_legnt_direction_vec + plane_vec*player_radius*X);
        sf::Vector2f ray_dir_loop = {(direction_vec*old_legnt_direction_vec + plane_vec*player_radius*X)/legnth_dir_vec_loop};

        

        //Mohahaha ful kod :)))))
        if (X == -1.0f)
        {
            ray_dir_1 = ray_dir_loop;
            distance_test_shark_to_player_1 = legnth_dir_vec_loop;
        } else if (X == 1.0f)
        {
            ray_dir_2 = ray_dir_loop;
            distance_test_shark_to_player_2 = legnth_dir_vec_loop;
        } else
        {
            ray_dir = ray_dir_loop;
            distance_test_shark_to_player = legnth_dir_vec_loop;
        }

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
            side_dist_x = (position_vec.x/256 - map_x) * delta_x;
        }
        else
        {
            step_x = 1;
            side_dist_x = (-position_vec.x/256 + map_x + 1.0) * delta_x;

        }
        if (ray_dir_loop.y < 0)
        {
            step_y = -1;
            side_dist_y = (position_vec.y/256 - map_y) * delta_y;
        }
        else
        {
            step_y = 1;
            side_dist_y = (-position_vec.y/256 + map_y + 1.0) * delta_y;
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
            if (map.map_tiles.at(map_x + map.col_nr * map_y)->description == '1')
            {
                break;
            }   
        }

        if (side == 0)
        {
            
            if (X == -1.0f)
            {
                distance_ray1_wall = (side_dist_x-delta_x)*256;  
            }
            else if (X == 1.0f)
            {
                distance_ray2_wall = (side_dist_x-delta_x)*256;  
            }
            else //X ==0
            {
                distance_wall = (side_dist_x-delta_x)*256;  
            } 
                     
        }
        else if (X == -1.0f) //side == 1
        {
            distance_ray1_wall = (side_dist_y-delta_y)*256;
        }
        else if  (X == 1.0f)//side == 1
        {
            distance_ray2_wall = (side_dist_y-delta_y)*256;
        }
        else //side == 1
        {
            distance_wall = (side_dist_y-delta_y)*256;
        }
    }
    

    
    if (distance_ray1_wall > distance_test_shark_to_player_1 && distance_ray2_wall > distance_test_shark_to_player_2) //Starta aggro
    {
        //Här händer något och hajen ska röra sig mot spalaren, tagit från Tim
        
        sf::Vector2f copy_vec {position_vec};

        int difference_col {std::abs(player_x - shark_x)};
        int difference_row {std::abs(player_y - shark_y)};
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
            get_next_movement(t_delta, object_vector, direction_vec*old_legnt_direction_vec, distance_test_shark_to_player, n); //Enemys get next movement =0 i h-fil...??
        }
        else
        {
            for(int i {1}; i <= n; ++i)
            {
                get_next_movement(t_delta, object_vector, direction_vec*old_legnt_direction_vec, distance_test_shark_to_player, n);
                copy_vec += direction_vec*old_legnt_direction_vec / (static_cast<float>(n));
                int new_row { static_cast<int>(std::floor(copy_vec.y / (64*4)))};
                int new_col { static_cast<int>(std::floor(copy_vec.x / (64*4)))};
                if(map.map_tiles.at(new_col + map.col_nr * new_row)->description == '1')
                {
                    break;
                }
                if(i == n)
                {
                    get_next_movement(t_delta, object_vector, direction_vec*old_legnt_direction_vec, distance_test_shark_to_player, n);
                }
            }
        }
        
    }
    return;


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

void Enemy::render(sf::RenderWindow & window)
{
    std::shared_ptr<Player> player = player_ptr.lock();
    //Röd linje från testhaj till vägg men i riktning mot spelaren
    // Rita ut en ray mellan haj och palyer
    
    sf::VertexArray lines(sf::Lines);
    sf::Vector2f player_pos_vec= player ->get_position();
    float player_radius =  player -> get_radius();

    

    lines.append(sf::Vertex(sf::Vector2f(position_vec.x, position_vec.y), sf::Color::Blue));
    lines.append(sf::Vertex(sf::Vector2f(position_vec.x + distance_wall*ray_dir.x ,position_vec.y + distance_wall*ray_dir.y ), sf::Color::Blue));

    lines.append(sf::Vertex(sf::Vector2f(position_vec.x, position_vec.y), sf::Color::Red));
    lines.append(sf::Vertex(sf::Vector2f(position_vec.x + distance_test_shark_to_player*ray_dir.x , position_vec.y + distance_test_shark_to_player*ray_dir.y ), sf::Color::Red));

    lines.append(sf::Vertex(sf::Vector2f(position_vec.x, position_vec.y), sf::Color::Green));
    lines.append(sf::Vertex(sf::Vector2f(position_vec.x + distance_test_shark_to_player_1*ray_dir_1.x , position_vec.y + distance_test_shark_to_player_1*ray_dir_1.y ), sf::Color::Green));

    lines.append(sf::Vertex(sf::Vector2f(position_vec.x, position_vec.y), sf::Color::Green));
    lines.append(sf::Vertex(sf::Vector2f(position_vec.x + distance_test_shark_to_player_2*ray_dir_2.x , position_vec.y + distance_test_shark_to_player_2*ray_dir_2.y ), sf::Color::Green));

    lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x + player_radius*plane_vec.x, player_pos_vec.y+ player_radius*plane_vec.y), sf::Color::Yellow));
    lines.append(sf::Vertex(sf::Vector2f(player_pos_vec.x - player_radius*plane_vec.x, player_pos_vec.y- player_radius*plane_vec.y), sf::Color::Yellow));


    window.draw(lines); 

    sprite.setPosition(position_vec);
    sprite.setRotation(angle);
    window.draw(sprite);
}