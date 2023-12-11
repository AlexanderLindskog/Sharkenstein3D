#include "Boss.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "Projectile.h"
#include "Player.h"
#include "Map.h"
#include <cmath>
#include <iostream>
#include <string>
#include "Data.h"
#include "Star.h"
#include "Chainsaw.h"
#include "Bullet.h"

Boss::Boss(Data const& game_data, Data_desc const& description,
           float const& theta, std::shared_ptr<Player> const& p_ptr, Map& map)
: Enemy{game_data.boss_spawn.x, game_data.boss_spawn.y, game_data, description, theta, p_ptr, map}
{
}

void Boss::handle_collision(Game_Object* game_object, Game_Object_Vector & game_objects)
{
    if(dynamic_cast<Projectile*>(game_object) || dynamic_cast<Chainsaw*>(game_object) || dynamic_cast<Bullet*>(game_object))
    {
        if (hp != 1 && invincibility_frame <= 0)
        {
            hp -= 1;
            invincibility_frame = 0.5;
        }
        else if (hp == 1 && invincibility_frame <= 0)
        {
            game_objects.push_back(std::make_shared<Star>(position_vec.x, position_vec.y, game_data, Data_desc {"grand_star", "grand_star"}, 0));
            expired = true;
        }
    }
}

void Boss::update(sf::Time const& t_delta, Game_Object_Vector & object_vector)
{
    weapon_cooldown -= t_delta.asSeconds();
    invincibility_frame -= t_delta.asSeconds();
    search(t_delta, object_vector);
}

void Boss::get_next_movement(sf::Time const& t_delta, Game_Object_Vector & object_vector,
                              sf::Vector2f const distance_vec, float const distance_vec_lenght, bool player_is_seen)
{
    if (!player_is_seen || (hp >  5 && distance_vec_lenght > 700 )
                        || (hp <= 5 && distance_vec_lenght > 1500))
    {
        position_vec += speed * t_delta.asSeconds() * distance_vec / distance_vec_lenght;
    }
    set_angle(distance_vec);
    use_weapon(object_vector);
}    


void Boss::use_weapon(Game_Object_Vector & object_vector)
{
    if (weapon_cooldown > 0)
    {
        return;
    }
    weapon_cooldown = instance_stats.at("weapon_time");

    sf::Vector2f offset {};

    if (hp > 5)
    {
        offset.x = 2 * radius * cos(angle * M_PI / 180);
        offset.y = 2 * radius * sin(angle * M_PI / 180);
        offset += position_vec;

        object_vector.push_back(std::make_shared<Projectile>(offset.x, offset.y, game_data, Data_desc {"projectile", "projectile"}, angle));
        return;
    }
    // hp <= 5
    for (int i {-1}; i <= 1; ++i)
    {
        offset.x = 2 * radius * cos((angle + i * 30) * M_PI / 180);
        offset.y = 2 * radius * sin((angle + i * 30) * M_PI / 180);
        offset += position_vec;

        object_vector.push_back(std::make_shared<Projectile>(offset.x, offset.y, game_data, Data_desc {"projectile", "projectile"}, angle + i * 15));
    }
    
}

std::string Boss::get_type_name() 
{
    return "boss";
}
