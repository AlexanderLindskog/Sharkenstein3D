#include "Range.h"
#include <SFML/Graphics.hpp>
#include <string>
#include "Player.h"
#include "Map.h"
#include "Projectile.h"
#include <cmath>
#include <vector>
#include "Data.h"
#include <memory>

Range::Range(float const x, float const y, Data& game_data, Data_desc const& description,
             float const& theta, std::shared_ptr<Player> const& p_ptr, Map const& map)
: Enemy{x, y, game_data, description, theta, p_ptr, map}
{
}


void Range::update(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    weapon_cooldown -= t_delta.asSeconds();
    search(t_delta, object_vector);
}

void Range::get_next_movement(sf::Time const& t_delta, std::vector<std::shared_ptr<Game_Object>> & object_vector,
                              sf::Vector2f const distance_vec, float const distance_vec_lenght, int const n)
{
    if (!n_terms(n))
    {
        position_vec += speed * t_delta.asSeconds() * distance_vec / distance_vec_lenght;
    }
    set_angle(distance_vec);
    use_weapon(object_vector);
}

bool Range::n_terms(int const n)
{
    return n <= 3;
}

void Range::use_weapon(std::vector<std::shared_ptr<Game_Object>> & object_vector)
{
    if (weapon_cooldown <= 0)
    {
        sf::Vector2f offset {};
        offset.x = 2 * radius * cos(angle * M_PI / 180 + M_PI_2);
        offset.y = 2 * radius * sin(angle * M_PI / 180 + M_PI_2);
        offset += position_vec;

        object_vector.push_back(std::make_shared<Projectile>(offset.x, offset.y, game_data, Data_desc {"projectile", "projectile"}, angle + 90));
        
        weapon_cooldown = game_data.stats.at(get_type_name()).at("weapon_time");
    }
}

std::string Range::get_type_name() 
{
    return "range";
}
