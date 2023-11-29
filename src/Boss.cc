#include "Boss.h"
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include <typeinfo>
#include "Projectile.h"
#include "Player.h"
#include "Map.h"
#include <cmath>
#include <iostream>
#include <string>
#include "Data.h"
#include "Star.h"
#include "Chainpowerup.h"

Boss::Boss(Data& game_data, Data_desc const& description,
           float const& theta, std::shared_ptr<Player> const& p_ptr, Map const& map)
: Enemy{game_data.boss_spawn.x, game_data.boss_spawn.y, game_data, description, theta, p_ptr, map}
{
}

void Boss::handle_collision(Game_Object* game_object, std::vector<std::shared_ptr<Game_Object>> & game_objects)
{
    if(typeid(*game_object) == typeid(Projectile) || typeid(*game_object) == typeid(Chainpowerup))
    {
        if (hp != 1)
        {
            hp -= 1;
        }
        else
        {
            game_objects.push_back(std::make_shared<Star>(position_vec.x, position_vec.y, game_data, Data_desc {"grand_star", "grand_star"}, 0));
            expired = true;
        }
    }
}

void Boss::update(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    if (hp <= 5)
    {
        if (hp <= 3)
        {
            weapon_cooldown -= 2 * t_delta.asSeconds();
        }
        weapon_cooldown -= t_delta.asSeconds();
    }
    search(t_delta, object_vector);
}

void Boss::get_next_movement(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector,
                              sf::Vector2f const distance_vec, float const distance_vec_lenght, int const n)
{
    if (hp == 8 || hp == 3)
    {
        speed = 50;
    }
    set_angle(distance_vec);
    if (hp >=  6)
    {
        position_vec += speed * t_delta.asSeconds() * distance_vec / distance_vec_lenght;
    }
    else if (hp >= 1)
    {
        if (hp == 5)
        {
            speed = 50;
        }
        if (!n_terms(n))
        {
            position_vec += speed * t_delta.asSeconds() * distance_vec / distance_vec_lenght;
        }
        use_weapon(object_vector);
    }
}    

bool Boss::n_terms(int const n)
{
    if (hp >= 6)
    {
        return n == 0;
    }
    else
    {
        return n >= 1;
    }
}

void Boss::use_weapon(std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    if (weapon_cooldown <= 0)
    {
        for (int i {-1}; i <= 1; ++i)
        {
            sf::Vector2f offset {};
            offset.x = 2 * radius * cos((angle + i * 30) * M_PI / 180 + M_PI_2);
            offset.y = 2 * radius * sin((angle + i * 30) * M_PI / 180 + M_PI_2);
            offset += position_vec;

            object_vector.push_back(std::make_shared<Projectile>(offset.x, offset.y, game_data, Data_desc {"projectile", "projectile"}, angle + 90 + i * 15));
        }
        
        weapon_cooldown = game_data.stats.at(get_type_name()).at("weapon_time");
    }
}

std::string Boss::get_type_name() 
{
    return "boss";
}
